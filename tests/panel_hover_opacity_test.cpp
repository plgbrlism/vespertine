#include "config/config_types.h"
#include "tests/test_check.h"

namespace {

  void checkOpacities(
      const Style::SurfaceOpacities& o, float surface, float low, float container, float high, float highest,
      float hover
  ) {
    TEST_NEAR(o.surface, surface, 1e-4F);
    TEST_NEAR(o.containerLow, low, 1e-4F);
    TEST_NEAR(o.container, container, 1e-4F);
    TEST_NEAR(o.containerHigh, high, 1e-4F);
    TEST_NEAR(o.containerHighest, highest, 1e-4F);
    TEST_NEAR(o.hover, hover, 1e-4F);
  }

} // namespace

int main() {
  checkOpacities(
      panelSurfaceOpacitiesForTransparencyMode(PanelTransparencyMode::Solid), 1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F
  );
  checkOpacities(
      panelSurfaceOpacitiesForTransparencyMode(PanelTransparencyMode::Soft), 0.80F, 0.84F, 0.88F, 0.91F, 0.94F, 0.86F
  );
  checkOpacities(
      panelSurfaceOpacitiesForTransparencyMode(PanelTransparencyMode::Glass), 0.48F, 0.52F, 0.58F, 0.64F, 0.70F, 0.55F
  );
  TEST_NEAR(panelHoverFillOpacityForTransparencyMode(PanelTransparencyMode::Solid), 1.0F, 1e-4F);
  TEST_NEAR(panelHoverFillOpacityForTransparencyMode(PanelTransparencyMode::Soft), 0.86F, 1e-4F);
  TEST_NEAR(panelHoverFillOpacityForTransparencyMode(PanelTransparencyMode::Glass), 0.55F, 1e-4F);
  return 0;
}
