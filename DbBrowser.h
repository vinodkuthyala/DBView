#include <QApplication>
#include <QMainWindow>
#include <QTreeView>
#include <QTableView>
#include <QStandardItemModel>
#include <libpq-fe.h>

class DbBrowser : public QWidget {
    Q_OBJECT
    public:
        DbBrowser(PGconn* conn, QWidget* parent = nullptr);
        void onItemClicked(const QModelIndex& index);
        void loadDatabases();
    private:
        void loadTableData(const QString& schema, const QString& table);
        void loadLefview();
        void loadRightview(const QString& schema, const QString& table);

        QTreeView* treeView;
        QTableView* tableView;
        QStandardItemModel* treemodel;
        QStandardItemModel* tableModel;
        PGconn* conn;
        
};
#pragma once
