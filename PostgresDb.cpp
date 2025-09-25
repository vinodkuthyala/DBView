#pragma once

#include <QMessageBox>
#include "PostgresDb.h"

PostgresDB::PostgresDB(QWidget* parent) : _parent(parent) {};

bool PostgresDB::connect(const QString& host, const QString& port,
    const QString& user, const QString& pass,
    const QString& db)
{
    QString connInfo = QString("host=%1 port=%2 user=%3 password=%4 dbname=%5")
        .arg(host, port, user, pass, db);

    _conn = PQconnectdb(connInfo.toUtf8().constData());

    if (PQstatus(_conn) != CONNECTION_OK) {
        //QMessageBox::critical(_parent, "Connection Failed",
            PQerrorMessage(_conn);
        disconnect();
        return false;
    }

    //QMessageBox::information(_parent, "Connected", "Connection successful!");
    return true;
}

bool PostgresDB::execCommand(const QString& sql) {
    if (!_conn) return false;

    PGresult* res = PQexec(_conn, sql.toUtf8().constData());

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        QMessageBox::critical(_parent, "SQL Error", PQerrorMessage(_conn));
        PQclear(res);
        return false;
    }
    PQclear(res);
    return true;
}

PGresult* PostgresDB::execQuery(const QString& sql) {
    if (!_conn) return nullptr;

    PGresult* res = PQexec(_conn, sql.toUtf8().constData());

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        QMessageBox::critical(_parent, "Query Error", PQerrorMessage(_conn));
        PQclear(res);
        return nullptr;
    }
    return res;
}

void PostgresDB::disconnect() {
    if (_conn) {
        PQfinish(_conn);
        _conn = nullptr;
    }
}

PostgresDB::~PostgresDB() { disconnect(); };