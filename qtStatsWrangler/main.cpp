#include "qtStatsWrangler.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    qtStatsWrangler window;
    window.show();
    return app.exec();
}
