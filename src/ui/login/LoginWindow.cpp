#include "./LoginWindow.h"
#include "../../crypto/helpers/CryptoHelpers.h"

LoginWindow::LoginWindow(Mode mode, QWidget *parent)
    : QDialog(parent)
{
    this->setWindowTitle("Login");
    this->setMinimumSize(400, 250);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Ограничивающий контейнер
    QWidget *container = new QWidget(this);
    container->setMinimumSize(200, 150);
    container->setMaximumSize(400, 200);
    QVBoxLayout *containerLayout = new QVBoxLayout(container);

    // Сообщение
    messageLabel = new QLabel(
        mode == Mode::UnlockVault ?
            QStringLiteral("Enter master PIN to unlock") :
            QStringLiteral("Enter PIN to reveal"),
        container
    );
    messageLabel->setAlignment(Qt::AlignCenter);
    messageLabel->setMinimumWidth(200);
    messageLabel->setWordWrap(true);
    containerLayout->addWidget(messageLabel);

    // PIN
    QWidget *pinRow = new QWidget(container);
    QHBoxLayout *pinLayout = new QHBoxLayout(pinRow);
    pinLayout->setContentsMargins(0, 10, 0, 10);

    QLabel *pinLabel = new QLabel("PIN:", pinRow);
    pinLabel->setMinimumWidth(40);

    pinInput = new QLineEdit(pinRow);
    pinInput->setEchoMode(QLineEdit::Password);
    pinInput->setMinimumWidth(100);
    pinInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    pinInput->setFocus();

    pinLayout->addWidget(pinLabel);
    pinLayout->addWidget(pinInput);
    containerLayout->addWidget(pinRow);

    // Кнопка
    loginButton = new QPushButton("Unlock", container);
    loginButton->setMinimumWidth(120);
    loginButton->setMaximumWidth(200);
    loginButton->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    // Кнопка изначально заблокирована
    loginButton->setEnabled(false);
    containerLayout->addWidget(loginButton, 0, Qt::AlignCenter);

    mainLayout->addWidget(container, 0, Qt::AlignHCenter);

    // Обработчики
    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::checkPin);
    connect(pinInput, &QLineEdit::returnPressed, this, &LoginWindow::checkPin);
    connect(pinInput, &QLineEdit::textChanged, this, &LoginWindow::onPinTextChanged);
}

void LoginWindow::onPinTextChanged(const QString& text)
{
    // Кнопка активна только если введён хотя бы один символ
    loginButton->setEnabled(!text.isEmpty());
}

void LoginWindow::checkPin()
{
    if (!loginButton->isEnabled()) return;

    loginButton->setEnabled(false);
    pinInput->setEnabled(false);
    messageLabel->setText(QStringLiteral("Verifying..."));

    const QByteArray key = CryptoHelpers::generateFirstLayerKey(pinInput->text());
    emit pinEntered(key);
}

void LoginWindow::onInvalidPin()
{
    loginButton->setEnabled(true);
    pinInput->setEnabled(true);
    pinInput->clear();
    pinInput->setFocus();
    messageLabel->setText(QStringLiteral("Invalid PIN or corrupted vault"));
}