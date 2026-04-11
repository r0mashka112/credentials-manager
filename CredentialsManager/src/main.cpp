#include "./ui/main/MainWindow.h"
#include "./ui/login/LoginWindow.h"
#include "./services/DataLoader/DataLoader.h"

#include <windows.h>
#include <QIcon>
#include <QMessageBox>
#include <QApplication>

// Функция для проверки отладчика
bool checkDebugger() {
    if (IsDebuggerPresent()) {
        QMessageBox::critical(
            nullptr,
            "Security Alert",
            "Debugger detected! Application will be closed."
        );

        return true;
    }
    return false;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    if (checkDebugger()) {
        return 0;
    }

    a.setWindowIcon(QIcon(":/static/images/icon.png"));

    MainWindow *mainWindow = nullptr;
    auto* loginWindow = new LoginWindow(LoginWindow::Mode::UnlockVault);

    QObject::connect(
        loginWindow,
        &LoginWindow::pinEntered,
        [&](const QByteArray& key)
        {
            DataLoader loader;
            auto creds = loader.loadDataFromFile(DataLoader::defaultFilePath(), key);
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
