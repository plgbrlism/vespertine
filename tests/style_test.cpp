#include "tests/test_check.h"
#include "ui/palette.h"
#include "ui/style.h"

int main() {
  const auto originalShape = Style::cornerShape();
  const float originalHoverFillOpacity = Style::hoverFillOpacity();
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

  int hoverFillEmissions = 0;
  auto hoverFillConnection = Style::hoverFillOpacityChanged().connect([&hoverFillEmissions] { ++hoverFillEmissions; });
  Style::setHoverFillOpacity(0.65F);
  TEST_NEAR(Style::hoverFillOpacity(), 0.65F, 1e-4F);
  const ColorSpec hoverFill = hoverFillColorSpec();
  TEST_CHECK(hoverFill.role == ColorRole::Hover);
  TEST_NEAR(hoverFill.alpha, 0.65F, 1e-4F);
  Style::setHoverFillOpacity(0.65F);
  TEST_CHECK(hoverFillEmissions == 1);
  Style::setHoverFillOpacity(2.0F);
  TEST_NEAR(Style::hoverFillOpacity(), 1.0F, 1e-4F);
  TEST_CHECK(hoverFillEmissions == 2);
  hoverFillConnection.disconnect();
  Style::setHoverFillOpacity(originalHoverFillOpacity);

  Style::setCornerShape(originalShape);
  return 0;
}
