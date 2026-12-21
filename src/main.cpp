#include <QGuiApplication>

#include "shell/ApplicationShell.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    scqt::ApplicationShell shell(app);
    if (!shell.start()) {
        return 1;
    }
    return app.exec();
}
