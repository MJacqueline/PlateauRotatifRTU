#include "client/ihm_principal.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    IHM_principal w;
    w.show();

    return a.exec();
}
