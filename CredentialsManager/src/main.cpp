#include "./ui/main/MainWindow.h"
#include "./ui/login/LoginWindow.h"
#include "./services/DataLoader.h"
#include "./security/AntiDebug/AntiDebug.h"
#include "./security/IntegrityCheck/IntegrityCheck.h"

#include <windows.h>
#include <QIcon>
#include <QFile>
#include <QApplication>

int main(int argc, char *argv[])
{
    // 1. Проверка безопасности
    if (!Security::checkAntiDebug()) {
        return 1;
    }

    QApplication a(argc, argv);

    // Служебный режим только для генерации контрольной суммы
    if (QCoreApplication::arguments().contains("--generate-sig"))
        return Security::generateSignature() ? 0 : 1;

    // 2. Проверка целостности .text сегмента
    if (!Security::checkTextSegmentIntegrity()) {
        MessageBoxW(
            NULL,
            L"Application has been modified!\nIntegrity check failed.",
            L"Security Alert",
            MB_OK | MB_ICONERROR
        );

        return 1;
    }

    a.setWindowIcon(QIcon(":/static/images/icon.png"));

    MainWindow *mainWindow = nullptr;
    LoginWindow loginWindow(LoginWindow::Mode::UnlockVault);

    QObject::connect(
        &loginWindow,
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
                loginWindow.onInvalidPin();
                return;
            }

            loginWindow.accept();

            mainWindow = new MainWindow();
            mainWindow->setCredentials(creds);
            mainWindow->show();
        }
    );

    loginWindow.show();

    return a.exec();
}
