#include "appstyle.h"
#include "mainwindow.h"

#include <QApplication>
#include <QCoreApplication>
#include <QFont>

int main(int argc, char *argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

    QApplication app(argc, argv);
    app.setApplicationName("SensitiveFileGuardian");
    app.setOrganizationName("OpenAIPrototype");

    QFont font("Microsoft YaHei");
    font.setPointSize(10);
    app.setFont(font);
    app.setStyleSheet(AppStyle::stylesheet());

    MainWindow window;
    window.show();

    return app.exec();
}
