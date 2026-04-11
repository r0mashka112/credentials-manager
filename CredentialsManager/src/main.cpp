#include "./ui/main/MainWindow.h"
#include "./ui/login/LoginWindow.h"
#include "./security/AntiDebug.h"
#include "./services/DataLoader.h"

#include <windows.h>
#include <tlhelp32.h>
#include <QIcon>
#include <QApplication>

int main(int argc, char *argv[])
{
    // Проверка безопасности
    if (!Security::checkAntiDebug()) {
        return 1;
    }

    QApplication a(argc, argv);

    a.setWindowIcon(QIcon(":/static/images/icon.png"));

    MainWindow *mainWindow = nullptr;
    auto* loginWindow = new LoginWindow(LoginWindow::Mode::UnlockVault);

    QObject::connect(
        loginWindow,
        &LoginWindow::pinEntered,
        [&](const QByteArray& key)
        {
            DataLoader loader;

            auto creds = loader.loadDataFromFile(
                DataLoader::defaultFilePath(),
                key
            );

            if (creds.isEmpty())
            {
                loginWindow->onInvalidPin();
                return;
            }

            loginWindow->accept();

            mainWindow = new MainWindow();
            mainWindow->setCredentials(creds);
            mainWindow->show();
        }
    );

    loginWindow->show();

    return a.exec();
}
