#include "tests/test_check.h"
#include "ui/palette.h"
#include "ui/style.h"

int main() {
  const auto originalShape = Style::cornerShape();
  const Style::SurfaceOpacities originalSurfaceOpacities = Style::surfaceOpacities();
  TEST_CHECK(Style::cornerShape() == Style::CornerShapePreset::Standard);

  Style::setCornerShape(Style::CornerShapePreset::Sharp);
  TEST_NEAR(Style::scaledRadiusMd(1.0F), 0.0F, 1e-4F);
  TEST_NEAR(Style::scaledRadiusSm(1.0F), 0.0F, 1e-4F);

  Style::setCornerShape(Style::CornerShapePreset::Standard);
  TEST_NEAR(Style::scaledRadiusMd(1.0F), 6.0F, 1e-4F);
  TEST_NEAR(Style::scaledRadiusSm(1.0F), 3.0F, 1e-4F);

  Style::setCornerShape(Style::CornerShapePreset::Round);
  TEST_NEAR(Style::scaledRadiusMd(1.0F), 12.0F, 1e-4F);
  TEST_NEAR(Style::scaledRadiusSm(1.0F), 6.0F, 1e-4F);

  int emissions = 0;
  auto connection = Style::cornerShapeChanged().connect([&emissions] { ++emissions; });
  Style::setCornerShape(Style::CornerShapePreset::Standard);
  Style::setCornerShape(Style::CornerShapePreset::Standard);
  TEST_CHECK(emissions == 1);
  connection.disconnect();

  Style::setCornerShape(Style::CornerShapePreset::Sharp);
  TEST_NEAR(Style::scaledRadiusMd(1.5F), 0.0F, 1e-4F);

  Style::setCornerShape(Style::CornerShapePreset::Standard);
  TEST_NEAR(Style::scaledRadiusMd(1.5F), 9.0F, 1e-4F);
  TEST_NEAR(Style::scaledRadiusSm(1.5F), 4.5F, 1e-4F);

  Style::setCornerShape(Style::CornerShapePreset::Round);
  TEST_NEAR(Style::scaledRadiusMd(1.5F), 18.0F, 1e-4F);
  TEST_NEAR(Style::scaledRadiusSm(1.5F), 9.0F, 1e-4F);

  int surfaceOpacityEmissions = 0;
  auto surfaceOpacityConnection =
      Style::surfaceOpacitiesChanged().connect([&surfaceOpacityEmissions] { ++surfaceOpacityEmissions; });
  Style::SurfaceOpacities opacities = originalSurfaceOpacities;
  opacities.container = 0.58F;
  opacities.hover = 0.55F;
  Style::setSurfaceOpacities(opacities);
  TEST_NEAR(Style::surfaceOpacities().container, 0.58F, 1e-4F);
  const ColorSpec surfaceFill = surfaceFillColorSpec(ColorRole::SurfaceContainer);
  TEST_CHECK(surfaceFill.role == ColorRole::SurfaceContainer);
  TEST_CHECK(surfaceFill.applySurfaceOpacity);
  TEST_NEAR(resolveColorSpec(surfaceFill).a, 0.58F, 1e-4F);
  const ColorSpec hoverFill = hoverFillColorSpec();
  TEST_CHECK(hoverFill.role == ColorRole::Hover);
  TEST_CHECK(hoverFill.applySurfaceOpacity);
  TEST_NEAR(resolveColorSpec(hoverFill).a, 0.55F, 1e-4F);
  Style::setSurfaceOpacities(opacities);
  TEST_CHECK(surfaceOpacityEmissions == 1);
  opacities.container = 2.0F;
  Style::setSurfaceOpacities(opacities);
  TEST_NEAR(Style::surfaceOpacities().container, 1.0F, 1e-4F);
  TEST_CHECK(surfaceOpacityEmissions == 2);
  surfaceOpacityConnection.disconnect();
  Style::setSurfaceOpacities(originalSurfaceOpacities);

  Style::setCornerShape(originalShape);
  return 0;
}
