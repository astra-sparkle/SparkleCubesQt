#include "ApplicationShell.h"

#include <QGuiApplication>
#include <QQmlContext>
#include <QUrl>

#include "core/DbusCoreClient.h"

namespace scqt {

ApplicationShell::ApplicationShell(QGuiApplication &app)
    : app_(app)
{
    app_.setOrganizationName(QStringLiteral("SparkleCubes"));
    app_.setOrganizationDomain(QStringLiteral("sparklecubes.org"));
    app_.setApplicationName(QStringLiteral("SparkleCubesQt"));
    QGuiApplication::setApplicationDisplayName(QStringLiteral("Sparkle Cubes"));
    QGuiApplication::setApplicationVersion(
        QStringLiteral(SPARKLE_CUBES_QT_VERSION)
    );
    QGuiApplication::setDesktopFileName(
        QStringLiteral("org.sparklecubes.SparkleCubesQt")
    );
}

bool ApplicationShell::start() {
    client_ = std::make_unique<DbusCoreClient>();
    bridge_ = std::make_unique<CoreBridge>(client_.get());

    QQmlContext *context = engine_.rootContext();
    context->setContextProperty(QStringLiteral("bridge"), bridge_.get());
    context->setContextProperty(QStringLiteral("themeSource"), &theme_);
    context->setContextProperty(
        QStringLiteral("applicationTitle"),
        QGuiApplication::applicationDisplayName()
    );

    engine_.load(QUrl(QStringLiteral("qrc:/ui/main.qml")));
    if (engine_.rootObjects().isEmpty()) {
        return false;
    }

    bridge_->initialize();
    return true;
}

} // namespace scqt
