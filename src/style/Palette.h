#pragma once

#include <QColor>
#include <QString>

namespace scqt::palette {

double relativeLuminance(const QColor &color);
double contrastRatio(const QColor &first, const QColor &second);
QColor ensureContrast(
    const QColor &color,
    const QColor &background,
    double minimum = 4.5
);
QColor deriveAccent(const QColor &highlight, const QColor &background);
QColor readableForeground(
    const QColor &background,
    const QColor &light,
    const QColor &dark
);
QString rgbToHex(const QColor &color);

} // namespace scqt::palette
