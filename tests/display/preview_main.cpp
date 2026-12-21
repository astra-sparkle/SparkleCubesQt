// Persistent display-preview launcher for SparkleCubesQt.
// It uses the real CoreBridge, ThemeManager, list models and QML files, but
// substitutes MockCoreClient (fictional data) for the unavailable Core D-Bus
// service. Does not modify or replace any production source file.

#include <QGuiApplication>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QTimer>
#include <QEventLoop>
#include <QUrl>
#include <QDir>
#include <cstdio>

#include "MockCoreClient.h"
#include "bridge/CoreBridge.h"
#include "style/ThemeManager.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("SparkleCubes"));
    app.setOrganizationDomain(QStringLiteral("sparklecubes.org"));
    app.setApplicationName(QStringLiteral("SparkleCubesQtPreview"));
    QGuiApplication::setApplicationDisplayName(QStringLiteral("Sparkle Cubes（预览）"));
    QGuiApplication::setApplicationVersion(QStringLiteral("0.1.0-preview"));
    QGuiApplication::setDesktopFileName(QStringLiteral("org.sparklecubes.SparkleCubesQtPreview"));

    QString page;
    QString subpage;
    QString search;
    QString themeMode;
    QString screenshotPath;
    for (int i = 1; i < argc; ++i) {
        const QString arg = QString::fromLocal8Bit(argv[i]);
        if (arg == QStringLiteral("--page") && i + 1 < argc) {
            page = QString::fromLocal8Bit(argv[++i]);
        } else if (arg == QStringLiteral("--subpage") && i + 1 < argc) {
            subpage = QString::fromLocal8Bit(argv[++i]);
        } else if (arg == QStringLiteral("--search") && i + 1 < argc) {
            search = QString::fromLocal8Bit(argv[++i]);
        } else if (arg == QStringLiteral("--theme") && i + 1 < argc) {
            themeMode = QString::fromLocal8Bit(argv[++i]);
        } else if (arg == QStringLiteral("--screenshot") && i + 1 < argc) {
            screenshotPath = QString::fromLocal8Bit(argv[++i]);
        } else {
            std::fprintf(stderr, "用法: %s [--page install|search|manage|settings] [--subpage browse|installed|updates] [--search QUERY] [--theme system|light|dark] [--screenshot FILE]\n", argv[0]);
            return 2;
        }
    }

    scqt::MockCoreClient client;
    scqt::ThemeManager theme;
    scqt::CoreBridge bridge(&client);

    // Pre-warm all list models before the window is shown so the first frame
    // already contains fictional installed/update counts without a visible
    // page-switch flicker.
    bridge.initialize();
    {
        QEventLoop warmup;
        QTimer::singleShot(160, &bridge, [&bridge]() {
            bridge.setInstallSubpage(QStringLiteral("installed"));
        });
        QTimer::singleShot(270, &bridge, [&bridge]() {
            bridge.setInstallSubpage(QStringLiteral("updates"));
        });
        QTimer::singleShot(380, &bridge, [&bridge]() {
            bridge.setInstallSubpage(QStringLiteral("browse"));
        });
        QTimer::singleShot(520, &warmup, &QEventLoop::quit);
        warmup.exec();
    }

    QQmlApplicationEngine engine;
    QQmlContext *context = engine.rootContext();
    context->setContextProperty(QStringLiteral("bridge"), &bridge);
    context->setContextProperty(QStringLiteral("themeSource"), &theme);
    context->setContextProperty(
        QStringLiteral("applicationTitle"),
        QGuiApplication::applicationDisplayName()
    );

    const QString uiDir = QStringLiteral(SCQT_UI_DIR);
    engine.load(QUrl::fromLocalFile(uiDir + QStringLiteral("/main.qml")));
    if (engine.rootObjects().isEmpty()) {
        std::fprintf(stderr, "预览启动失败：无法加载 QML（%s/main.qml）\n", qPrintable(uiDir));
        return 1;
    }

    if (!screenshotPath.isEmpty()) {
        QTimer::singleShot(300, &app, [&]() {
            if (!themeMode.isEmpty()) {
                theme.setMode(themeMode);
            }
            if (!page.isEmpty()) {
                bridge.setTopPage(page);
            }
            if (!subpage.isEmpty() && page == QStringLiteral("install")) {
                bridge.setInstallSubpage(subpage);
            } else if (!subpage.isEmpty() && page == QStringLiteral("manage")) {
                bridge.setManageSubpage(subpage);
            }
            if (!search.isEmpty()) {
                bridge.runSearch(search);
            }
            QTimer::singleShot(500, &app, [&]() {
                auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
                if (window == nullptr) {
                    std::fprintf(stderr, "预览截图失败：根对象不是窗口\n");
                    app.exit(1);
                    return;
                }
                const QImage image = window->grabWindow();
                if (image.isNull()) {
                    std::fprintf(stderr, "预览截图失败：grabWindow 返回空图像\n");
                    app.exit(1);
                    return;
                }
                if (!image.save(screenshotPath)) {
                    std::fprintf(stderr, "预览截图失败：无法写入 %s\n", qPrintable(screenshotPath));
                    app.exit(1);
                    return;
                }
                std::fprintf(stderr, "预览截图已保存：%s (%dx%d)\n",
                             qPrintable(screenshotPath), image.width(), image.height());
                app.quit();
            });
        });
    }

    return app.exec();
}
