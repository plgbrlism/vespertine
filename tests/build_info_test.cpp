#include "app/build_info.h"
#include "tests/test_check.h"

#include <string>

int main() {
  const std::string expected = std::string("v")
      + std::string(vespertine::build_info::version())
      + " (noctalia fork "
      + std::string(vespertine::build_info::upstreamVersion())
      + ")";
  TEST_CHECK(vespertine::build_info::displayVersion() == expected);
  TEST_CHECK(!vespertine::build_info::upstreamVersion().empty());
  TEST_CHECK(vespertine::build_info::upstreamVersion() != "unknown");
  return 0;
}
