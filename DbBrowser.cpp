
#include <QHBoxLayout>
#include <QMessageBox>
#include <QHeaderView>
#include "DbBrowser.h"

DbBrowser::DbBrowser(PGconn* conn, QWidget* parent) 
    : conn(conn), QWidget(parent) 
{
    QWidget* central = new QWidget;
    QHBoxLayout* layout = new QHBoxLayout(central);

    treeView = new QTreeView;
    treemodel = new QStandardItemModel;
    treemodel->setHorizontalHeaderLabels({ "PostgreSQL Databases" });
    treeView->setModel(treemodel);

    tableView = new QTableView(this);
    tableModel = new QStandardItemModel(this);
    tableView->setModel(tableModel);

    layout->addWidget(treeView, 1);
    layout->addWidget(tableView, 2);
    setLayout(layout);

    tableView->horizontalHeader()->setVisible(true);
    tableView->verticalHeader()->setVisible(true);

    // optional: resize columns to fit contents
    //tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    //tableView->horizontalHeader()->setStretchLastSection(true);
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    connect(treeView, &QTreeView::clicked, this, &DbBrowser::onItemClicked);
}
void DbBrowser::onItemClicked(const QModelIndex& index)
{
    QStandardItem* item = treemodel->itemFromIndex(index);

    // Only react if it's a table node
    if (item->data(Qt::UserRole + 2).isValid()) {
        QString schema = item->data(Qt::UserRole + 1).toString();
        QString table = item->data(Qt::UserRole + 2).toString();

        loadRightview(schema, table);
    }
}

void DbBrowser::loadTableData(const QString& schema, const QString& table) {
    QString query = QString("SELECT * FROM \"%1\".\"%2\" LIMIT 100;")
        .arg(schema, table);

    PGresult* res = PQexec(conn, query.toUtf8().constData());

    if (PQresultStatus(res) == PGRES_TUPLES_OK) {

        int cols = PQnfields(res);
        tableModel->setColumnCount(cols);
        tableModel->setRowCount(0);
        QStringList headers;
        for (int c = 0; c < cols; c++)
            headers << PQfname(res, c);
        tableModel->setHorizontalHeaderLabels(headers);
        //qDebug() << "Headers:" << tableModel->horizontalHeaderItem(0)->text();

        for (int r = 0; r < PQntuples(res); r++) {
            QList<QStandardItem*> row;
            for (int c = 0; c < cols; c++) {
                row << new QStandardItem(PQgetvalue(res, r, c));
            }
            tableModel->appendRow(row);
        }
    }
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableView->resizeColumnsToContents();
    PQclear(res);
}

void DbBrowser::loadDatabases() 
{

    loadLefview();
}

void DbBrowser::loadLefview()
{
    treemodel->clear();
    treemodel->setHorizontalHeaderLabels({ "Databases / Schemas / Tables" });

    // Example: assume you’re already connected to one DB
    PGresult* res = PQexec(conn,
        "SELECT schema_name FROM information_schema.schemata "
        "WHERE schema_name NOT LIKE 'pg_%' AND schema_name <> 'information_schema';");

    if (PQresultStatus(res) == PGRES_TUPLES_OK) {
        for (int i = 0; i < PQntuples(res); i++) {
            QString schema = PQgetvalue(res, i, 0);
            QStandardItem* schemaItem = new QStandardItem(schema);

            // Load tables under schema
            QString query = QString("SELECT tablename FROM pg_tables WHERE schemaname='%1';").arg(schema);
            PGresult* res2 = PQexec(conn, query.toUtf8().constData());

            if (PQresultStatus(res2) == PGRES_TUPLES_OK) {
                for (int j = 0; j < PQntuples(res2); j++) {
                    QString table = PQgetvalue(res2, j, 0);
                    QStandardItem* tableItem = new QStandardItem(table);
                    tableItem->setData(schema, Qt::UserRole + 1);
                    tableItem->setData(table, Qt::UserRole + 2);
                    schemaItem->appendRow(tableItem);
                }
            }
            PQclear(res2);

            treemodel->appendRow(schemaItem);
        }
    }
    PQclear(res);
}
void DbBrowser::loadRightview(const QString& schema, const QString& table)
{
    loadTableData(schema, table);
}


