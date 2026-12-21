#include <QColor>
#include <QtTest>

#include "style/Palette.h"

using namespace scqt;

class TestPalette : public QObject {
    Q_OBJECT

private slots:
    void hexRoundtrip();
    void accentReachesContrastOnLightBackground();
    void lightHighlightDarkenedForLightBackground();
    void alreadyContrastingColorIsPreserved();
    void midToneBackgroundDarkensToReachContrast();
    void readableForegroundPicksHigherContrast();
};

void TestPalette::hexRoundtrip() {
    QCOMPARE(
        palette::rgbToHex(QColor(47, 124, 246)),
        QStringLiteral("#2f7cf6")
    );
}

void TestPalette::accentReachesContrastOnLightBackground() {
    const QColor background(255, 255, 255);
    const QColor accent = palette::deriveAccent(
        QColor(47, 124, 246),
        background
    );
    QVERIFY(palette::contrastRatio(accent, background) >= 4.5);
}

void TestPalette::lightHighlightDarkenedForLightBackground() {
    const QColor background(255, 255, 255);
    const QColor accent = palette::ensureContrast(
        QColor(240, 240, 120),
        background,
        4.5
    );
    QVERIFY(palette::contrastRatio(accent, background) >= 4.5);
}

void TestPalette::alreadyContrastingColorIsPreserved() {
    const QColor color(20, 40, 120);
    const QColor preserved = palette::ensureContrast(
        color,
        QColor(255, 255, 255),
        4.5
    );
    QCOMPARE(preserved, color);
}

void TestPalette::midToneBackgroundDarkensToReachContrast() {
    const QColor background(128, 128, 128);
    const QColor adjusted = palette::ensureContrast(
        QColor(235, 235, 235),
        background,
        4.5
    );
    QVERIFY(palette::contrastRatio(adjusted, background) >= 4.5);
}

void TestPalette::readableForegroundPicksHigherContrast() {
    const QColor light(255, 255, 255);
    const QColor dark(31, 35, 40);

    const QColor onBright = palette::readableForeground(
        QColor(61, 174, 233),
        light,
        dark
    );
    QCOMPARE(onBright, dark);
    QVERIFY(palette::contrastRatio(onBright, QColor(61, 174, 233)) >= 4.5);

    const QColor onDark = palette::readableForeground(
        QColor(26, 35, 126),
        light,
        dark
    );
    QCOMPARE(onDark, light);
    QVERIFY(palette::contrastRatio(onDark, QColor(26, 35, 126)) >= 4.5);
}

QTEST_GUILESS_MAIN(TestPalette)
#include "test_palette.moc"
