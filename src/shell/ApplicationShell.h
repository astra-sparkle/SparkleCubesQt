#pragma once

#include <QQmlApplicationEngine>
#include <memory>

#include "bridge/CoreBridge.h"
#include "core/CoreClient.h"
#include "style/ThemeManager.h"

class QGuiApplication;

namespace scqt {

// Owns the native application identity, QML engine and frontend services.
class ApplicationShell {
public:
    explicit ApplicationShell(QGuiApplication &app);
    bool start();

private:
    QGuiApplication &app_;
    ThemeManager theme_;
    std::unique_ptr<CoreClient> client_;
    std::unique_ptr<CoreBridge> bridge_;
    QQmlApplicationEngine engine_;
};

} // namespace scqt
