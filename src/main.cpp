#include "./ui/main/MainWindow.h"
#include "./ui/login/LoginWindow.h"

#include <QIcon>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setWindowIcon(QIcon(":/static/images/icon.png"));

    LoginWindow loginWindow;
    MainWindow *mainWindow = nullptr;

    QObject::connect(
        &loginWindow,
        &LoginWindow::loginSuccessful,
        [&](const QVector<Credential>& credentials) {
            mainWindow = new MainWindow();

            for (const auto& cred : credentials) {
                mainWindow->addCredentialRow(cred.url, cred.login, cred.password);
            }

            mainWindow->show();
        }
    );

    loginWindow.show();

    int result = a.exec();

    delete mainWindow;
    return result;
}
