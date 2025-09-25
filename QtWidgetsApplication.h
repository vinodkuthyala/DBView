#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_QtWidgetsApplication.h"
#include "PostgresDB.h"
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxlayout>
#include <QWidget>
#include <QStackedWidget>
#include <QTableView>
#include <QStandardItemModel>
#include "DbBrowser.h"
#include "SettingsManager.h"


class QtWidgetsApplication : public QMainWindow
{
    Q_OBJECT
public:
    QtWidgetsApplication(QWidget *parent = nullptr);
    ~QtWidgetsApplication();
    void testpgconnection();

public slots:
    void onTest();
    void createBrowser();
    void onNext();

private:
    Ui::QtWidgetsApplicationClass ui;
    PostgresDB* _postgresdb =nullptr;
    QLineEdit* txtHost;
    QLineEdit* txtPort;
    QLineEdit* txtUser;
    QLineEdit* txtPassword;
    QPushButton* btnTest;
    QPushButton* btnNext;
    QStackedWidget* stacked;
    DbBrowser* _dbBrowser;
    SettingsManager* _settingMgr;
};

