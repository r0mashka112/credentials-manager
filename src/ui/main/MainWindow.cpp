#include "./MainWindow.h"
#include "../login/LoginWindow.h"

#include <QTimer>
#include <QClipboard>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QApplication>

static QPushButton* makeRevealButton(QWidget* parent)
{
    auto* btn = new QPushButton(QStringLiteral("👁"), parent);
    btn->setFixedSize(24, 24);
    btn->setCursor(Qt::PointingHandCursor);
    return btn;
}

static QWidget* makeSecretCell(QLabel*& outLabel, QPushButton*& outButton, QWidget* parent)
{
    QWidget* cell = new QWidget(parent);
    QHBoxLayout* layout = new QHBoxLayout(cell);
    layout->setContentsMargins(2, 2, 2, 2);
    layout->setSpacing(2);

    outLabel = new QLabel(QStringLiteral("••••••"), cell);
    outLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    outButton = makeRevealButton(cell);

    layout->addWidget(outLabel);
    layout->addWidget(outButton);

    return cell;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->setWindowTitle("Credentials Manager");
    this->setMinimumSize(800, 400);

    // Центральный виджет
    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    setCentralWidget(central);

    // Поле фильтрации
    m_filterInput = new QLineEdit(central);
    m_filterInput->setPlaceholderText("Filter by website...");
    m_filterInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    mainLayout->addWidget(m_filterInput);

    // Таблица учётных данных
    m_credentialsTable = new QTableWidget(0, 3, central);
    m_credentialsTable->setHorizontalHeaderLabels({
        QStringLiteral("Website"),
        QStringLiteral("Login"),
        QStringLiteral("Password")
    });
    m_credentialsTable->verticalHeader()->setVisible(false);
    m_credentialsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_credentialsTable->setSelectionMode(QAbstractItemView::NoSelection);
    m_credentialsTable->setFocusPolicy(Qt::NoFocus);
    m_credentialsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    mainLayout->addWidget(m_credentialsTable);

    // Связь фильтрации
    connect(m_filterInput, &QLineEdit::textChanged, this, &MainWindow::filterTable);
}

void MainWindow::setCredentials(const QVector<Credential>& credentials)
{
    m_credentials = credentials;
    m_rows.clear();
    m_credentialsTable->setRowCount(0);

    for (const auto& cred : qAsConst(m_credentials))
        addCredentialRow(cred);
}

void MainWindow::addCredentialRow(const Credential& cred)
{
    const int row = m_credentialsTable->rowCount();
    m_credentialsTable->insertRow(row);
    m_credentialsTable->setItem(row, 0, new QTableWidgetItem(cred.url));

    CredentialRow rowData;
    QPushButton* loginBtn = nullptr;
    QPushButton* passBtn  = nullptr;

    m_credentialsTable->setCellWidget(row, 1, makeSecretCell(rowData.loginLabel, loginBtn, nullptr));
    m_credentialsTable->setCellWidget(row, 2, makeSecretCell(rowData.passLabel,  passBtn,  nullptr));
    m_rows.append(rowData);

    connect(loginBtn, &QPushButton::clicked, this, [this, row]() { onEyeClicked(row, true);  });
    connect(passBtn,  &QPushButton::clicked, this, [this, row]() { onEyeClicked(row, false); });
}

void MainWindow::onEyeClicked(int row, bool isLogin)
{
    auto* loginWindow  = new LoginWindow(LoginWindow::Mode::Reveal, this);

    connect(loginWindow, &LoginWindow::pinEntered, this, [this, loginWindow, row, isLogin](const QByteArray& key) {
        const QString text = isLogin ?
            m_credentials[row].decryptLogin(key) :
            m_credentials[row].decryptPassword(key);

        if (text.isEmpty()) { loginWindow->onInvalidPin(); return; }

        loginWindow->accept();
        revealSecret(text, row, isLogin);
    });
    connect(loginWindow, &QDialog::finished, loginWindow, &QObject::deleteLater);

    loginWindow->exec();
}

void MainWindow::revealSecret(const QString& text, int row, bool isLogin)
{
    if (row < 0 || row >= m_rows.size()) return;

    CredentialRow& rowData = m_rows[row];
    QLabel*  label = isLogin ? rowData.loginLabel : rowData.passLabel;
    QTimer*& timer = isLogin ? rowData.loginTimer  : rowData.passTimer;

    label->setText(text);
    QApplication::clipboard()->setText(text);

    // Перезапуск таймера если уже раскрыт
    if (timer) {
        timer->stop();
        timer->deleteLater();
    }

    timer = new QTimer(this);
    timer->setSingleShot(true);

    connect(timer, &QTimer::timeout, this, [this, row, isLogin]() {
        CredentialRow& rd = m_rows[row];
        QTimer*& timer = isLogin ? rd.loginTimer : rd.passTimer;
        QLabel* label = isLogin ? rd.loginLabel : rd.passLabel;

        label->setText(QStringLiteral("••••••"));
        timer->deleteLater();
        timer = nullptr;
    });

    timer->start(3000);
}

void MainWindow::filterTable(const QString &text)
{
    for (int i = 0; i < m_credentialsTable->rowCount(); ++i) {
        const bool match = m_credentialsTable->item(i, 0)->text().contains(text, Qt::CaseInsensitive);
        m_credentialsTable->setRowHidden(i, !match);
    }
}
