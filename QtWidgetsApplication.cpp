#include "QtWidgetsApplication.h"
#include <QLabel>




QtWidgetsApplication::QtWidgetsApplication(QWidget *parent)
    : QMainWindow(parent)
{
    stacked = new QStackedWidget(this);
    setCentralWidget(stacked);

    //---- Page 0 (sub-frame with entries + button) ----
    QWidget* page0 = new QWidget;
    QVBoxLayout* layout1 = new QVBoxLayout(page0);

    txtHost = new QLineEdit();
    txtHost->setPlaceholderText("Host (e.g., localhost)");

    txtPort = new QLineEdit();
    txtPort->setPlaceholderText("Port (e.g., 5432)");

    txtUser = new QLineEdit();
    txtUser->setPlaceholderText("Username");

    txtPassword = new QLineEdit();
    txtPassword->setPlaceholderText("Password");
    txtPassword->setEchoMode(QLineEdit::Password);

    btnTest = new QPushButton("Test Connection");
    btnNext = new QPushButton("Next");
    btnNext->setDisabled(true);

    layout1->addWidget(txtHost);
    layout1->addWidget(txtPort);
    layout1->addWidget(txtUser);
    layout1->addWidget(txtPassword);
    layout1->addWidget(btnTest);
    layout1->addWidget(btnNext);
    connect(btnTest, &QPushButton::clicked,
        this, &QtWidgetsApplication::onTest);

    connect(btnNext, &QPushButton::clicked,
        this, &QtWidgetsApplication::onNext);

    stacked->addWidget(page0); // index 0

   // ==================== page2=======================

    if (!_postgresdb)
    {
        _postgresdb = new PostgresDB(this);
    }
    if (!_settingMgr)
        _settingMgr = new SettingsManager();

}

QtWidgetsApplication::~QtWidgetsApplication()
{
    delete _postgresdb;
    delete _settingMgr;
}

void  QtWidgetsApplication::testpgconnection() {
}

void QtWidgetsApplication::onTest()
{

    QString host = txtHost->text();
    QString port = txtPort->text();
    QString user = txtUser->text();
    QString pass = txtPassword->text();

    if (_postgresdb->connect("localhost", "5432", "postgres", "Born@1995", "postgres"))
    {
        btnNext->setEnabled(true);
        createBrowser();
    }

}
void QtWidgetsApplication::createBrowser()
{

    QWidget* page1 = new QWidget;
    QVBoxLayout* layout2 = new QVBoxLayout(page1);
    _dbBrowser = new DbBrowser(_postgresdb->getConnection(), page1);
    //_dbBrowser->setStyleSheet("background: lightblue;");
    layout2->addWidget(new QLabel("Page 1 reached!"));
    layout2->addWidget(_dbBrowser);

    // Add pages to stacked widget
    
    stacked->addWidget(page1); // index 1

}
void QtWidgetsApplication::onNext()
{
    // ---- Switch to table when Next is clicked ----
    _dbBrowser->loadDatabases();
    stacked->setCurrentIndex(1);
}

