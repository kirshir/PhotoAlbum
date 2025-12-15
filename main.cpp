#include <QApplication>
#include <QDir>
#include "usermanager.h"
#include "photomanager.h"
#include "logindialog.h"
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("New Photo Album");
    app.setApplicationVersion("1.0");

    QFont defaultFont = app.font();
    defaultFont.setPointSize(12);
    app.setFont(defaultFont);

    app.setStyleSheet(
        "QPushButton {"
        "  min-height: 30px;"
        "  padding: 6px 10px;"
        "}"
    );

    qRegisterMetaType<Album*>("Album*");
    qRegisterMetaType<Photo*>("Photo*");

    QDir dataDir(QDir::homePath() + "/.photoalbum");
    if (!dataDir.exists()) {
        dataDir.mkpath(".");
    }

    UserManager userManager;
    PhotoManager photoManager;

    if (!userManager.loadAppState(&photoManager)) {
        userManager.saveAppState();
    }

    while (true) {
    LoginDialog loginDialog(&userManager);
    if (loginDialog.exec() != QDialog::Accepted) {
            break;
    }

    User* currentUser = loginDialog.getSelectedUser();
    if (!currentUser) {
            break;
    }

    userManager.setCurrentUsername(currentUser->getUsername());

    MainWindow mainWindow(currentUser, &userManager, &photoManager);
    mainWindow.showMaximized();

        int result = app.exec();

        userManager.saveAppState();

        if (result != 0) {
            break;
        }
    }

    return 0;
}
