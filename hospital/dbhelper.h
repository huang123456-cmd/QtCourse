// dbhelper.h
#ifndef DBHELPER_H
#define DBHELPER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>

class DBHelper
{
public:
    static DBHelper* getInstance();
    bool openDB();
    void closeDB();

private:
    DBHelper();
    static DBHelper* m_instance;
    QSqlDatabase m_db;

    void createTables();
};

#endif // DBHELPER_H

