#pragma once
#include <libpq-fe.h>
#include <QString>
class PostgresDB {
    

public:
    PostgresDB(QWidget* parent);
    PostgresDB() = delete;
    bool connect(const QString& host, const QString& port,
        const QString& user, const QString& pass,
        const QString& db ="postgres");

    bool execCommand(const QString& sql);
    PGresult* execQuery(const QString& sql);
    void disconnect();
    PGconn* getConnection() const
    {
        return _conn;
    }

    ~PostgresDB();
private:
    QWidget* _parent = nullptr;
    PGconn* _conn = nullptr;
};