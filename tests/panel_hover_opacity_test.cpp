#include "config/config_types.h"
#include "tests/test_check.h"

int main() {
  TEST_NEAR(panelHoverFillOpacityForTransparencyMode(PanelTransparencyMode::Solid), 1.0F, 1e-4F);
  TEST_NEAR(panelHoverFillOpacityForTransparencyMode(PanelTransparencyMode::Soft), 0.88F, 1e-4F);
  TEST_NEAR(panelHoverFillOpacityForTransparencyMode(PanelTransparencyMode::Glass), 0.65F, 1e-4F);
  return 0;
}
