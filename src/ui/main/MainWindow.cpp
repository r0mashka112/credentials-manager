#include "./MainWindow.h"
#include "../common/RevealButton.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->setWindowTitle("Credentials Manager");
    this->setMinimumSize(800, 400);

    // Центральный виджет
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    // Поле фильтрации
    filterInput = new QLineEdit(central);
    filterInput->setPlaceholderText("Filter by website...");
    filterInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    mainLayout->addWidget(filterInput);

    // Таблица учётных данных
    QStringList headers = {"Website", "Login", "Password"};

    credentialsTable = new QTableWidget(0, 3, central);
    credentialsTable->setHorizontalHeaderLabels(headers);
    credentialsTable->verticalHeader()->setVisible(false);
    credentialsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    credentialsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    credentialsTable->setSelectionMode(QAbstractItemView::NoSelection);
    credentialsTable->setFocusPolicy(Qt::NoFocus);
    credentialsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    credentialsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    credentialsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);

    mainLayout->addWidget(credentialsTable);

    addCredentialRow("https://google.com", "user1@gmail.com", "pass123");
    addCredentialRow("https://github.com", "dev_user", "github_pass");
    addCredentialRow("https://stackoverflow.com", "coder123", "stack_pass");

    // Связь фильтрации
    connect(filterInput, &QLineEdit::textChanged, this, &MainWindow::filterTable);
}

void MainWindow::addCredentialRow(const QString& website, const QString& login, const QString& password)
{
    int row = credentialsTable->rowCount();
    credentialsTable->insertRow(row);

    m_loginData[row] = login;
    m_passwordData[row] = password;

    // Website
    QTableWidgetItem *websiteWidget = new QTableWidgetItem(website);
    credentialsTable->setItem(row, 0, websiteWidget);

    // Login с кнопкой
    QWidget* loginCell = new QWidget();
    QHBoxLayout *loginLayout = new QHBoxLayout(loginCell);
    loginLayout->setContentsMargins(2, 2, 2, 2);
    loginLayout->setSpacing(2);

    QLabel *loginLabel = new QLabel(
        QString(login.length(), QChar(0x2022))
    );
    loginLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    // Сохраняем лейбл в мап по уникальному ключу
    QString loginKey = QString("login_%1").arg(row);
    m_labelMap[loginKey] = loginLabel;

    RevealButton *loginButton = new RevealButton();
    loginButton->setProperty("row", row);
    loginButton->setProperty("type", "login");
    loginButton->setProperty("revealed", false);
    connect(loginButton, &RevealButton::clicked, this, &MainWindow::onEyeClicked);

    loginLayout->addWidget(loginLabel);
    loginLayout->addWidget(loginButton);
    credentialsTable->setCellWidget(row, 1, loginCell);

    // Password с кнопкой
    QWidget *passWidget = new QWidget();
    QHBoxLayout* passLayout = new QHBoxLayout(passWidget);
    passLayout->setContentsMargins(2, 2, 2, 2);
    passLayout->setSpacing(2);

    QLabel *passLabel = new QLabel(
        QString(login.length(), QChar(0x2022))
        );
    passLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    // Сохраняем лейбл в мап по уникальному ключу
    QString passKey = QString("password_%1").arg(row);
    m_labelMap[passKey] = passLabel;

    RevealButton *passButton = new RevealButton();
    passButton->setProperty("row", row);
    passButton->setProperty("type", "password");
    passButton->setProperty("revealed", false);
    connect(passButton, &RevealButton::clicked, this, &MainWindow::onEyeClicked);

    passLayout->addWidget(passLabel);
    passLayout->addWidget(passButton);
    credentialsTable->setCellWidget(row, 2, passWidget);
}

void MainWindow::onEyeClicked()
{
    RevealButton* btn = qobject_cast<RevealButton*>(sender());
    if (!btn) return;

    int row = btn->property("row").toInt();
    QString type = btn->property("type").toString();
    bool revealed = btn->property("revealed").toBool();

    // Формируем ключ для поиска лейбла
    QString key = QString("%1_%2").arg(type).arg(row);
    QLabel* label = m_labelMap.value(key, nullptr);
    if (!label) return;

    QString realText = (type == "login") ? m_loginData[row] : m_passwordData[row];

    if (revealed) {
        // Скрываем обратно — показываем точки
        label->setText(QString(realText.length(), QChar(0x2022)));
        btn->setProperty("revealed", false);

        // Останавливаем и удаляем таймер
        if (m_revealTimers.contains(btn)) {
            m_revealTimers[btn]->stop();
            delete m_revealTimers.take(btn);
        }
    } else {
        // Показываем реальный текст
        label->setText(realText);
        btn->setProperty("revealed", true);

        // Копируем в буфер обмена
        QClipboard *clipboard = QApplication::clipboard();
        clipboard->setText(realText);

        // Показываем всплывающую подсказку
        QString message = (type == "login") ? "Login copied" : "Password copied";
        QToolTip::showText(btn->mapToGlobal(QPoint(0, -30)), message);

        // Создаём таймер для автоматического скрытия
        QTimer *timer = new QTimer(this);
        timer->setSingleShot(true);
        m_revealTimers[btn] = timer;

        connect(timer, &QTimer::timeout, this, [this, btn, row, type]() {
            QString key = QString("%1_%2").arg(type).arg(row);
            QLabel* lbl = m_labelMap.value(key, nullptr);
            if (lbl) {
                QString realText = (type == "login") ? m_loginData[row] : m_passwordData[row];
                lbl->setText(QString(realText.length(), QChar(0x2022)));
            }
            btn->setProperty("revealed", false);
            m_revealTimers.remove(btn);
        });

        timer->start(500);
    }
}

void MainWindow::filterTable(const QString &text)
{
    for (int i = 0; i < credentialsTable->rowCount(); ++i) {
        bool match = credentialsTable->item(i, 0)->text().contains(text, Qt::CaseInsensitive);
        credentialsTable->setRowHidden(i, !match);
    }
}
