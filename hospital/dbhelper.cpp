// dbhelper.cpp
#include "DBHelper.h"

DBHelper* DBHelper::m_instance = nullptr;

DBHelper* DBHelper::getInstance()
{
    if(m_instance == nullptr){
        m_instance = new DBHelper();
    }
    return m_instance;
}

DBHelper::DBHelper()
{
    // 使用 MySQL 驱动
    m_db = QSqlDatabase::addDatabase("QMYSQL");
    m_db.setHostName("localhost");
    m_db.setPort(3306);
    m_db.setDatabaseName("hospital");
    m_db.setUserName("root");
    m_db.setPassword("H12z34l56");
}

bool DBHelper::openDB()
{
    if(!m_db.open()){
        QMessageBox::critical(nullptr, "数据库连接失败",
            "错误信息: " + m_db.lastError().text() +
            "\n\n请检查：\n1. MySQL 服务是否启动\n2. 账号密码是否正确\n3. Navicat 中是否已创建 hospital 数据库");
        return false;
    }
    createTables();
    return true;
}

void DBHelper::closeDB()
{
    if(m_db.isOpen()) m_db.close();
}

void DBHelper::createTables()
{
    QSqlQuery q;
    // MySQL 语法建表
    QString createUser = R"(
    CREATE TABLE IF NOT EXISTS User (
        ID VARCHAR(32) PRIMARY KEY,
        FULLNAME VARCHAR(50),
        USERNAME VARCHAR(50) UNIQUE,
        PASSWORD VARCHAR(50)
    ) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
    )";
    q.exec(createUser);

    QString createPatient = R"(
    CREATE TABLE IF NOT EXISTS Patient (
        ID VARCHAR(50) PRIMARY KEY,
        ID_CARD VARCHAR(20),
        NAME VARCHAR(50),
        SEX INTEGER,
        DOB VARCHAR(20),
        HEIGHT REAL,
        WEIGHT REAL,
        MOBILEPHONE VARCHAR(20),
        AGE INTEGER,
        CREATEDTIMESTAMP VARCHAR(50)
    ) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
    )";
    q.exec(createPatient);

    // 初始化管理员账号 (MySQL 语法: INSERT IGNORE)
    QSqlQuery initQuery;
    initQuery.exec(R"(INSERT IGNORE INTO User(ID,FULLNAME,USERNAME,PASSWORD)
    VALUES ('u001','系统管理员','admin','123456');)");
}
