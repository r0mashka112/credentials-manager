#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "../../schemas/Credential.h"

#include <QTimer>
#include <QLabel>
#include <QMainWindow>
#include <QLineEdit>
#include <QTableWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    void setCredentials(const QVector<Credential>& credentials);

private:
    struct CredentialRow {
        QLabel* loginLabel = nullptr;
        QLabel* passLabel = nullptr;
        QTimer* loginTimer = nullptr;
        QTimer* passTimer = nullptr;
    };

    QLineEdit *m_filterInput;
    QTableWidget *m_credentialsTable;

    QVector<CredentialRow> m_rows;
    QVector<Credential> m_credentials;

    void onEyeClicked(int row, bool isLogin);
    void addCredentialRow(const Credential& cred);
    void revealSecret(const QString& text, int row, bool isLogin);

private slots:
    void filterTable(const QString &text);
};

#endif // MAINWINDOW_H