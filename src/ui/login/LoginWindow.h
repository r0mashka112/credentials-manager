#pragma once

#include "../../schemas/Credential.h"

#include <QDialog>
#include <QLabel>
#include <QTimer>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class LoginWindow : public QDialog {
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow() = default;

private:
    QLabel *messageLabel;
    QLineEdit *pinInput;
    QPushButton *loginButton;

private slots:
    void onPinTextChanged(const QString& text);
    void checkPin();

signals:
    void loginSuccessful(const QVector<Credential>& credentials);
};