#include "ThemeManager.h"

#include <QCoreApplication>
#include <QEvent>
#include <QGuiApplication>
#include <QPalette>

#include "Palette.h"

namespace scqt {

namespace {

const QHash<QString, QColor> kLightTokens = {
    {QStringLiteral("background"), QColor(242, 243, 245)},
    {QStringLiteral("surface"), QColor(255, 255, 255)},
    {QStringLiteral("card"), QColor(255, 255, 255)},
    {QStringLiteral("border"), QColor(214, 218, 222)},
    {QStringLiteral("text"), QColor(31, 35, 40)},
    {QStringLiteral("muted"), QColor(96, 105, 115)},
    {QStringLiteral("success"), QColor(30, 122, 73)},
    {QStringLiteral("warning"), QColor(154, 103, 16)},
    {QStringLiteral("danger"), QColor(192, 57, 43)},
};

const QHash<QString, QColor> kDarkTokens = {
    {QStringLiteral("background"), QColor(24, 26, 30)},
    {QStringLiteral("surface"), QColor(34, 37, 42)},
    {QStringLiteral("card"), QColor(40, 44, 50)},
    {QStringLiteral("border"), QColor(62, 68, 76)},
    {QStringLiteral("text"), QColor(236, 239, 242)},
    {QStringLiteral("muted"), QColor(158, 167, 176)},
    {QStringLiteral("success"), QColor(86, 196, 132)},
    {QStringLiteral("warning"), QColor(231, 178, 84)},
    {QStringLiteral("danger"), QColor(232, 110, 96)},
};

const QString kModeSystem = QStringLiteral("system");
const QString kModeLight = QStringLiteral("light");
const QString kModeDark = QStringLiteral("dark");

bool isValidMode(const QString &mode) {
    return mode == kModeSystem || mode == kModeLight || mode == kModeDark;
}

QColor opaque(const QColor &color) {
    return QColor(color.red(), color.green(), color.blue());
}

} // namespace

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent)
    , settings_(QStringLiteral("SparkleCubes"), QStringLiteral("SparkleCubesQt"))
    , mode_(settings_.value(QStringLiteral("appearance/mode"), kModeSystem)
                .toString())
{
    if (!isValidMode(mode_)) {
        mode_ = kModeSystem;
    }

    if (auto *app = qobject_cast<QGuiApplication *>(QCoreApplication::instance())) {
        app->installEventFilter(this);
    }

    recompute();
}

bool ThemeManager::eventFilter(QObject *watched, QEvent *event) {
    if (watched == QCoreApplication::instance()
        && event->type() == QEvent::ApplicationPaletteChange) {
        recompute();
        emit changed();
    }
    return QObject::eventFilter(watched, event);
}

QString ThemeManager::accent() const {
    return palette::rgbToHex(accent_);
}

QString ThemeManager::onAccent() const {
    return palette::rgbToHex(
        palette::readableForeground(
            accent_,
            QColor(255, 255, 255),
            QColor(31, 35, 40)
        )
    );
}

void ThemeManager::setMode(const QString &mode) {
    if (!isValidMode(mode) || mode == mode_) {
        return;
    }
    mode_ = mode;
    settings_.setValue(QStringLiteral("appearance/mode"), mode);
    recompute();
    emit changed();
}

QHash<QString, QColor> ThemeManager::resolveTokens() const {
    if (mode_ == kModeLight) {
        return kLightTokens;
    }
    if (mode_ == kModeDark) {
        return kDarkTokens;
    }

    auto *app = qobject_cast<QGuiApplication *>(QCoreApplication::instance());
    if (app == nullptr) {
        return kLightTokens;
    }

    const QPalette palette = app->palette();
    const QColor window = opaque(palette.color(QPalette::Window));
    const QColor base = opaque(palette.color(QPalette::Base));
    const QColor text = opaque(palette.color(QPalette::Text));
    const QColor muted = opaque(palette.color(QPalette::PlaceholderText));
    const QColor border = opaque(palette.color(QPalette::Mid));
    const bool dark = palette.color(QPalette::Window).lightness() < 128;
    const auto &paletteTokens = dark ? kDarkTokens : kLightTokens;

    return {
        {QStringLiteral("background"), window},
        {QStringLiteral("surface"), base},
        {QStringLiteral("card"), base},
        {QStringLiteral("border"), border},
        {QStringLiteral("text"), text},
        {QStringLiteral("muted"), muted},
        {QStringLiteral("success"), paletteTokens.value(QStringLiteral("success"))},
        {QStringLiteral("warning"), paletteTokens.value(QStringLiteral("warning"))},
        {QStringLiteral("danger"), paletteTokens.value(QStringLiteral("danger"))},
    };
}

QColor ThemeManager::systemHighlight() const {
    auto *app = qobject_cast<QGuiApplication *>(QCoreApplication::instance());
    if (app != nullptr) {
        const QColor highlight = app->palette().color(QPalette::Highlight);
        if (highlight.isValid()) {
            return opaque(highlight);
        }
    }
    return QColor(47, 124, 246);
}

void ThemeManager::recompute() {
    tokens_ = resolveTokens();
    const QColor accent = palette::deriveAccent(
        systemHighlight(),
        tokens_.value(QStringLiteral("surface"))
    );
    accent_ = palette::ensureContrast(
        accent,
        tokens_.value(QStringLiteral("surface")),
        4.5
    );
}

QString ThemeManager::hex(const QString &name) const {
    return palette::rgbToHex(tokens_.value(name));
}

} // namespace scqt
