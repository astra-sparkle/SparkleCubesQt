#include "Palette.h"

#include <algorithm>
#include <cmath>

namespace scqt::palette {

namespace {

double clamp01(double value) {
    return std::max(0.0, std::min(1.0, value));
}

double channelToLinear(double channel) {
    if (channel <= 0.04045) {
        return channel / 12.92;
    }
    return std::pow((channel + 0.055) / 1.055, 2.4);
}

QColor opaque(const QColor &color) {
    return QColor(color.red(), color.green(), color.blue());
}

} // namespace

double relativeLuminance(const QColor &color) {
    const double r = color.red() / 255.0;
    const double g = color.green() / 255.0;
    const double b = color.blue() / 255.0;
    return 0.2126 * channelToLinear(r) + 0.7152 * channelToLinear(g)
        + 0.0722 * channelToLinear(b);
}

double contrastRatio(const QColor &first, const QColor &second) {
    const double firstLuminance = relativeLuminance(first);
    const double secondLuminance = relativeLuminance(second);
    const double lighter = std::max(firstLuminance, secondLuminance);
    const double darker = std::min(firstLuminance, secondLuminance);
    return (lighter + 0.05) / (darker + 0.05);
}

QColor ensureContrast(
    const QColor &color,
    const QColor &background,
    double minimum
) {
    if (contrastRatio(color, background) >= minimum) {
        return opaque(color);
    }

    const bool darken = contrastRatio(QColor(0, 0, 0), background)
        >= contrastRatio(QColor(255, 255, 255), background);

    float hue = 0.0f;
    float saturation = 0.0f;
    float lightness = 0.0f;
    color.getHslF(&hue, &saturation, &lightness);

    QColor best = opaque(color);
    double bestRatio = contrastRatio(best, background);
    const double step = 0.02;
    for (int attempt = 0; attempt < 50; ++attempt) {
        const double nextLightness = clamp01(
            darken ? lightness - step : lightness + step
        );
        lightness = static_cast<float>(nextLightness);
        const QColor candidate = QColor::fromHslF(
            hue,
            saturation,
            lightness
        );
        const double ratio = contrastRatio(candidate, background);
        if (ratio > bestRatio) {
            best = candidate;
            bestRatio = ratio;
        }
        if (ratio >= minimum) {
            return candidate;
        }
    }
    return best;
}

QColor deriveAccent(const QColor &highlight, const QColor &background) {
    return ensureContrast(highlight, background, 4.5);
}

QColor readableForeground(
    const QColor &background,
    const QColor &light,
    const QColor &dark
) {
    return contrastRatio(background, light) >= contrastRatio(background, dark)
        ? opaque(light)
        : opaque(dark);
}

QString rgbToHex(const QColor &color) {
    return opaque(color).name(QColor::HexRgb);
}

} // namespace scqt::palette
