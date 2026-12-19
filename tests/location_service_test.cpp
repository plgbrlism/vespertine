#include "config/config_service.h"
#include "dbus/network/network_types.h"
#include "i18n/i18n_service.h"
#include "net/http_client.h"
#include "system/location_service.h"
#include "tests/test_check.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <print>
#include <string>
#include <string_view>
#include <unistd.h>

namespace {

  int g_failures = 0;

  void expect(bool condition, const std::string& message) {
    if (!condition) {
      std::println(stderr, "location_service_test: FAIL: {}", message);
      ++g_failures;
    }
  }

  void writeConfig(const std::filesystem::path& path, std::string_view locationConfig) {
    std::ofstream file(path);
    file << "[location]\n" << locationConfig;
  }

} // namespace

int main() {
  const auto root =
      std::filesystem::temp_directory_path() / ("vespertine-location-service-test-" + std::to_string(::getpid()));
  const auto configHome = root / "config";
  const auto stateHome = root / "state";
  const auto cacheHome = root / "cache";
  const auto configDir = configHome / "vespertine";
  const auto configPath = configDir / "config.toml";

  std::filesystem::remove_all(root);
  std::filesystem::create_directories(configDir);
  std::filesystem::create_directories(stateHome);
  std::filesystem::create_directories(cacheHome);
  ::setenv("VESPERTINE_CONFIG_HOME", configHome.c_str(), 1);
  ::setenv("VESPERTINE_STATE_HOME", stateHome.c_str(), 1);
  ::setenv("XDG_CACHE_HOME", cacheHome.c_str(), 1);

  writeConfig(configPath, "auto_locate = false\naddress = \"\"\nlatitude = 52.52\nlongitude = 13.405\n");
  i18n::Service::instance().init("en");

  {
    ConfigService config;
    HttpClient http;
    http.setOfflineMode(true);
    LocationService location(config, http);
    location.initialize();

    auto resolved = location.resolvedLocation();
    expect(resolved.has_value(), "manual coordinates should provide a location at startup");
    if (resolved.has_value()) {
      TEST_NEAR(resolved->latitude, 52.52, 1e-9);
      TEST_NEAR(resolved->longitude, 13.405, 1e-9);
      expect(resolved->sourceLabel == "Manual", "manual location source was not labelled");
    }
    expect(!location.resolving(), "manual coordinates should not start network resolution");

    int changes = 0;
    location.addChangeCallback([&changes] { ++changes; });

    writeConfig(configPath, "auto_locate = false\naddress = \"\"\nlatitude = 40.7128\nlongitude = -74.006\n");
    config.forceReload();
    resolved = location.resolvedLocation();
    expect(changes == 1, "changing manual coordinates should publish a location change");
    TEST_CHECK(resolved.has_value());
    TEST_NEAR(resolved->latitude, 40.7128, 1e-9);
    TEST_NEAR(resolved->longitude, -74.006, 1e-9);

    writeConfig(configPath, "auto_locate = false\naddress = \"\"\nlatitude = 40.7128\n");
    config.forceReload();
    expect(changes == 2, "removing one manual coordinate should publish a location change");
    expect(!location.resolvedLocation().has_value(), "incomplete manual coordinates should not provide a location");

    writeConfig(configPath, "auto_locate = true\naddress = \"\"\nlatitude = 51.5072\nlongitude = -0.1276\n");
    config.forceReload();
    expect(changes == 3, "enabling automatic location should publish a location change");
    expect(location.resolving(), "automatic location should take priority over manual coordinates");
    expect(!location.resolvedLocation().has_value(), "manual coordinates should not bypass automatic resolution");

    writeConfig(configPath, "auto_locate = false\naddress = \"\"\nlatitude = 51.5072\nlongitude = -0.1276\n");
    config.forceReload();
    resolved = location.resolvedLocation();
    expect(changes == 4, "switching back to manual coordinates should publish a location change");
    TEST_CHECK(resolved.has_value());
    TEST_NEAR(resolved->latitude, 51.5072, 1e-9);
    TEST_NEAR(resolved->longitude, -0.1276, 1e-9);
  }

  auto networkState = [](bool connected, std::string interfaceName, std::string ipv4, std::string ssid,
                         bool vpnConnected) {
    NetworkState state;
    state.connected = connected;
    state.interfaceName = std::move(interfaceName);
    state.ipv4 = std::move(ipv4);
    state.ssid = std::move(ssid);
    state.vpnConnected = vpnConnected;
    return state;
  };
  const auto cachePath = cacheHome / "vespertine" / "location.json";
  std::filesystem::create_directories(cachePath.parent_path());
  {
    std::ofstream cache(cachePath);
    cache
        << R"({"auto_locate": true, "address": "", "latitude": 52.52, "longitude": 13.405, )"
        << R"("name": "Berlin, Germany", "source_label": "Auto"})";
  }
  writeConfig(configPath, "auto_locate = true\naddress = \"\"\n");

  // A route change (VPN up/down, network switch) re-resolves auto_locate after
  // a debounce instead of waiting for the 6-hour refresh.
  {
    auto now = std::chrono::system_clock::time_point{} + std::chrono::hours(100);
    ConfigService config;
    config.forceReload();
    HttpClient http;
    http.setOfflineMode(true);
    LocationService location(config, http, [&now] { return now; });
    location.initialize();
    TEST_CHECK(location.resolvedLocation().has_value());

    // First route only establishes the baseline: no refresh is armed.
    const int cachedTimeout = location.pollTimeoutMs();
    TEST_CHECK(cachedTimeout > 5 * 60 * 60 * 1000);
    location.onNetworkChanged(networkState(true, "eth0", "192.168.1.10", "", false));
    TEST_CHECK(location.pollTimeoutMs() == cachedTimeout);

    // Signal/scan noise leaves the route identity intact.
    auto noisyRoute = networkState(true, "eth0", "192.168.1.10", "", false);
    noisyRoute.scanning = true;
    noisyRoute.signalStrength = 80;
    location.onNetworkChanged(noisyRoute);
    TEST_CHECK(location.pollTimeoutMs() == cachedTimeout);

    // VPN coming up changes the route: a 3-second debounce is armed.
    now += std::chrono::seconds(1);
    location.onNetworkChanged(networkState(true, "eth0", "192.168.1.10", "", true));
    const int armed = location.pollTimeoutMs();
    TEST_CHECK(armed > 0);
    TEST_CHECK(armed <= 3000);

    // Before the deadline tick() does nothing.
    location.tick();
    TEST_CHECK(location.pollTimeoutMs() > 0);

    // At the deadline tick() starts the geolocate request (in flight -> -1);
    // the last known location stays published until the lookup lands.
    now += std::chrono::seconds(3);
    location.tick();
    TEST_CHECK(location.pollTimeoutMs() == -1);
    TEST_CHECK(location.resolvedLocation().has_value());
  }

  // VPN reconnect flapping inside the debounce window coalesces into one lookup.
  {
    auto now = std::chrono::system_clock::time_point{} + std::chrono::hours(200);
    ConfigService config;
    config.forceReload();
    HttpClient http;
    http.setOfflineMode(true);
    LocationService location(config, http, [&now] { return now; });
    location.initialize();
    TEST_CHECK(location.resolvedLocation().has_value());

    location.onNetworkChanged(networkState(true, "eth0", "192.168.1.10", "", false));
    location.onNetworkChanged(networkState(true, "eth0", "192.168.1.10", "", true));
    now += std::chrono::seconds(2);
    location.onNetworkChanged(networkState(true, "eth0", "192.168.1.10", "", false));
    const int rearmed = location.pollTimeoutMs();
    TEST_CHECK(rearmed > 2500);
    TEST_CHECK(rearmed <= 3000);

    // The first deadline passed, but the debounce moved with the latest change.
    now += std::chrono::seconds(2);
    location.tick();
    TEST_CHECK(location.pollTimeoutMs() > 0);

    now += std::chrono::seconds(1);
    location.tick();
    TEST_CHECK(location.pollTimeoutMs() == -1);
  }

  // Disconnecting cancels a pending refresh; reconnecting arms a new one.
  {
    auto now = std::chrono::system_clock::time_point{} + std::chrono::hours(300);
    ConfigService config;
    config.forceReload();
    HttpClient http;
    http.setOfflineMode(true);
    LocationService location(config, http, [&now] { return now; });
    location.initialize();
    TEST_CHECK(location.resolvedLocation().has_value());

    location.onNetworkChanged(networkState(true, "eth0", "192.168.1.10", "", false));
    now += std::chrono::seconds(1);
    location.onNetworkChanged(networkState(true, "eth0", "192.168.1.10", "", true));
    TEST_CHECK(location.pollTimeoutMs() <= 3000);

    location.onNetworkChanged(networkState(false, "", "", "", false));
    TEST_CHECK(location.pollTimeoutMs() > 5 * 60 * 60 * 1000);
    now += std::chrono::seconds(10);
    location.tick();
    TEST_CHECK(location.pollTimeoutMs() > 0);

    location.onNetworkChanged(networkState(true, "eth0", "192.168.1.10", "", false));
    const int reconnected = location.pollTimeoutMs();
    TEST_CHECK(reconnected > 0);
    TEST_CHECK(reconnected <= 3000);
  }

  return 0;
}
