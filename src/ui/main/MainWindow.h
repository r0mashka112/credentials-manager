#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "../common/RevealButton.h"

#include <QMainWindow>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QMap>
#include <QLabel>
#include <QVBoxLayout>
#include <QTimer>
#include <QToolTip>
#include <QClipboard>
#include <QApplication>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QLineEdit *filterInput;
    QTableWidget *credentialsTable;

    QMap<int, QString> m_loginData;
    QMap<int, QString> m_passwordData;
    QMap<QString, QLabel*> m_labelMap;
    QMap<RevealButton*, QTimer*> m_revealTimers;

    void addCredentialRow(const QString& website, const QString& login, const QString& password);

private slots:
    void filterTable(const QString &text);
    void onEyeClicked();
};

#endif // MAINWINDOW_H