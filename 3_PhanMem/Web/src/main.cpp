#include "ui/MainWindow.h"
#include "ui/Theme.h"

#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[]) {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif
    QApplication app(argc, argv);
    QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    QApplication::setApplicationName(QStringLiteral("QLYCONGTAC"));
    QApplication::setApplicationDisplayName(QStringLiteral("Quản lý công tác - Tiểu đoàn 1"));

    AppUi::applyLightFusionTheme(app);
    app.setStyleSheet(AppUi::mainStyleSheet());

    MainWindow window;
    window.show();
    return app.exec();
}
