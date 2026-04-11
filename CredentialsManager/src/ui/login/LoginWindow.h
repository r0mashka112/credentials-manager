#pragma once

#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class LoginWindow : public QDialog {
    Q_OBJECT

public:
    enum class Mode { UnlockVault, Reveal };

    explicit LoginWindow(Mode mode, QWidget* parent = nullptr);

    void onInvalidPin();

private:
    QLabel *messageLabel;
    QLineEdit *pinInput;
    QPushButton *loginButton;

    void checkPin();

private slots:
    void onPinTextChanged(const QString& text);

signals:
    void pinEntered(const QByteArray& key);
};