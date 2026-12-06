#include "app/build_info.h"

#include "vespertine_git_revision.h"

namespace vespertine::build_info {

  std::string_view version() noexcept { return VESPERTINE_VERSION; }

  std::string_view upstreamVersion() noexcept { return VESPERTINE_UPSTREAM_VERSION; }

  std::string_view revision() noexcept { return VESPERTINE_GIT_REVISION; }

  std::string displayVersion() {
    std::string label = "v";
    label += version();
    label += " (noctalia fork ";
    label += upstreamVersion();
    label += ')';
    return label;
  }

} // namespace vespertine::build_info
