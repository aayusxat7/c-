#include <QApplication>
#include "app/UI.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    FailFirstUI window;
    window.show();
    window.initialize();
    
    return app.exec();
}