#include "system/desktop_entry_launch.h"

#include <cstdio>
#include <cstdlib>
#include <print>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

namespace {

  bool expect(bool condition, const char* message) {
    if (!condition) {
      std::println(stderr, "desktop_entry_launch_test: {}", message);
    }
    return condition;
  }

  bool expectArgs(
      const std::optional<desktop_entry_launch::PreparedCommand>& command, const std::vector<std::string>& expected,
      const char* message
  ) {
    if (!expect(command.has_value(), message)) {
      return false;
    }
    if (command->args == expected) {
      return true;
    }

    std::println(stderr, "desktop_entry_launch_test: {}", message);
    std::print(stderr, "  expected:");
    for (const auto& arg : expected) {
      std::print(stderr, " [{}]", arg);
    }
    std::print(stderr, "\n  actual:");
    for (const auto& arg : command->args) {
      std::print(stderr, " [{}]", arg);
    }
    std::println(stderr, "");
    return false;
  }

  std::string makeExecutableFixture() {
    char path[] = "/tmp/vespertine-terminal-fixture-XXXXXX";
    const int fd = mkstemp(path);
    if (fd >= 0) {
      close(fd);
      chmod(path, 0700);
    }
    return path;
  }

  std::string makeExecutableFixtureNamed(const char* name) {
    char dir[] = "/tmp/vespertine-terminal-fixture-dir-XXXXXX";
    if (mkdtemp(dir) == nullptr) {
      return {};
    }

    std::string path(dir);
    path.push_back('/');
    path.append(name);

    FILE* file = std::fopen(path.c_str(), "w");
    if (file != nullptr) {
      std::fclose(file);
      chmod(path.c_str(), 0700);
    }
    return path;
  }

  std::string dirnameOf(const std::string& path) {
    const auto slash = path.rfind('/');
    return slash == std::string::npos ? std::string{} : path.substr(0, slash);
  }

} // namespace

int main() {
  bool ok = true;

  ok = expectArgs(
           desktop_entry_launch::prepareCommand("Telegram -- %U", false), {"Telegram", "--"},
           "Telegram-style Exec with trailing %U should keep the option separator"
       )
      && ok;

  ok = expectArgs(
           desktop_entry_launch::prepareCommand("sample --name %% --file %f --url %U --keep", false),
           {"sample", "--name", "%", "--file", "--url", "--keep"}, "field codes should be removed"
       )
      && ok;

  ok = expectArgs(
           desktop_entry_launch::prepareCommand("sample --title \"Hello World\" --single 'Two Words'", false),
           {"sample", "--title", "Hello World", "--single", "Two Words"}, "quoted arguments should stay together"
       )
      && ok;

  ok = expectArgs(
           desktop_entry_launch::prepareCommand(R"(/bin/sh -c "\\$SHELL -i -c scrcpy")", false),
           {"/bin/sh", "-c", "$SHELL -i -c scrcpy"},
           "desktop-entry escaping should preserve a shell variable in a quoted argument"
       )
      && ok;

  ok = expectArgs(
           desktop_entry_launch::prepareCommand("SAL_USE_VCLPLUGIN=gtk3 libreoffice --writer %U", false),
           {"env", "SAL_USE_VCLPLUGIN=gtk3", "libreoffice", "--writer"},
           "leading environment assignments should be passed through env"
       )
      && ok;

  ok = expectArgs(
           desktop_entry_launch::prepareCommand("FOO=\"a b\" _BAR1=2 sample --opt=value", false),
           {"env", "FOO=a b", "_BAR1=2", "sample", "--opt=value"}, "quoted environment assignments should stay together"
       )
      && ok;

  ok = expect(
           !desktop_entry_launch::prepareCommand("FOO=bar", false).has_value(),
           "assignment-only command should not prepare an argv"
       )
      && ok;

  desktop_entry_launch::PrepareOptions terminalOptions;
  const std::string fakeTerminal = makeExecutableFixture();
  terminalOptions.terminalCandidates = {"missing-terminal-candidate", fakeTerminal};
  ok = expectArgs(
           desktop_entry_launch::prepareCommand("sample --flag", true, terminalOptions),
           {fakeTerminal, "-e", "sh", "-lc", "sample --flag"},
           "terminal candidates should use the first executable candidate"
       )
      && ok;
  std::remove(fakeTerminal.c_str());

  // Terminal candidates keep literal backslashes inside double quotes.
  const std::string backslashTerminal = makeExecutableFixture();
  terminalOptions.terminalCandidates = {backslashTerminal + R"( --title "a\\b")"};
  const auto backslashCommand = desktop_entry_launch::prepareCommand("sample", true, terminalOptions);
  std::remove(backslashTerminal.c_str());
  ok = expectArgs(
           backslashCommand, {backslashTerminal, "--title", R"(a\\b)", "-e", "sh", "-lc", "sample"},
           "terminal backslashes should stay literal"
       )
      && ok;

  const char* oldPathRaw = std::getenv("PATH");
  const bool hadOldPath = oldPathRaw != nullptr;
  const std::string oldPath = hadOldPath ? oldPathRaw : std::string{};
  const std::string fakeGnomeTerminal = makeExecutableFixtureNamed("gnome-terminal");
  const std::string fakeTerminalDir = dirnameOf(fakeGnomeTerminal);
  if (!fakeTerminalDir.empty()) {
    setenv("PATH", (fakeTerminalDir + ":" + oldPath).c_str(), 1);
  }
  terminalOptions.terminalCandidates = {"gnome-terminal"};
  ok = expectArgs(
           desktop_entry_launch::prepareCommand("sample --flag", true, terminalOptions),
           {"gnome-terminal", "--", "sh", "-lc", "sample --flag"},
           "gnome-style terminals should use -- before the shell command"
       )
      && ok;
  if (hadOldPath) {
    setenv("PATH", oldPath.c_str(), 1);
  } else {
    unsetenv("PATH");
  }
  std::remove(fakeGnomeTerminal.c_str());
  rmdir(fakeTerminalDir.c_str());

  desktop_entry_launch::PrepareOptions noTerminalDiscovery;
  noTerminalDiscovery.useSystemTerminalDiscovery = false;
  ok = expect(
           !desktop_entry_launch::prepareCommand("sample --flag", true, noTerminalDiscovery).has_value(),
           "terminal preparation should fail when discovery is disabled and no candidates are provided"
       )
      && ok;

  ok = expect(
           !desktop_entry_launch::prepareCommand(" %f %U ", false).has_value(),
           "field-code-only command should not prepare an empty argv"
       )
      && ok;

  const std::vector<std::string> terminalArgs{"ghostty", "-e", "sh", "-lc", R"(echo "a b" 'c')"};
  ok = expectArgs(
           desktop_entry_launch::wrapCommand("niri msg action spawn -- $CMD", terminalArgs),
           {"niri", "msg", "action", "spawn", "--", "ghostty", "-e", "sh", "-lc", R"(echo "a b" 'c')"},
           "terminal command should be appended after the custom command"
       )
      && ok;
  // Quoted placeholders hand the shell a string that re-parses to the same argv.
  ok = expectArgs(
           desktop_entry_launch::wrapCommand(R"(sh -c "exec $CMD")", terminalArgs),
           {"sh", "-c", R"(exec 'ghostty' '-e' 'sh' '-lc' 'echo "a b" '\''c'\''')"},
           "double-quoted placeholder should re-parse"
       )
      && ok;
  ok = expectArgs(
           desktop_entry_launch::wrapCommand("sh -c 'exec $CMD'", terminalArgs),
           {"sh", "-c", R"(exec 'ghostty' '-e' 'sh' '-lc' 'echo "a b" '\''c'\''')"},
           "single-quoted placeholder should re-parse"
       )
      && ok;

  return ok ? 0 : 1;
}
