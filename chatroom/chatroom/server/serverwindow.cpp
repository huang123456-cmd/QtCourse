#include "ServerWindow.h"
#include "ui_ServerWindow.h"
#include <QDateTime>

ServerWindow::ServerWindow(QWidget *parent)
    : QWidget(parent), ui(new Ui::ServerWindow), m_server(new ChatServer(this))
{
    ui->setupUi(this);
    ui->logEdit->setReadOnly(true);
    ui->btnStop->setEnabled(false);
    ui->statusLabel->setText("状态：未启动");

    connect(ui->btnStart, &QPushButton::clicked, this, &ServerWindow::startServer);
    connect(ui->btnStop,  &QPushButton::clicked, this, &ServerWindow::stopServer);

    connect(m_server, &ChatServer::logMessage,    this, &ServerWindow::appendLog);
    connect(m_server, &ChatServer::userListChanged, this, &ServerWindow::updateUsers);
    connect(m_server, &ChatServer::systemMessage,   this, &ServerWindow::appendSystem);
}

ServerWindow::~ServerWindow() { delete ui; }

void ServerWindow::startServer()
{
    const quint16 port = static_cast<quint16>(ui->portSpin->value());
    if (m_server->start(port)) {
        ui->btnStart->setEnabled(false);
        ui->btnStop->setEnabled(true);
        ui->statusLabel->setText(QString("状态：监听中，端口 %1").arg(port));
        appendLog("服务器已启动");
    } else {
        appendLog("服务器启动失败：" + m_server->errorString());
    }
}

void ServerWindow::stopServer()
{
    m_server->stop();
    ui->btnStart->setEnabled(true);
    ui->btnStop->setEnabled(false);
    ui->statusLabel->setText("状态：已停止");
    appendLog("服务器已停止");
}

void ServerWindow::appendLog(const QString &text)
{
    ui->logEdit->append(QString("[%1] %2")
                            .arg(QDateTime::currentDateTime().toString("hh:mm:ss"), text));
}

void ServerWindow::updateUsers(const QStringList &users)
{
    appendLog("当前在线用户：" + users.join(", "));
}

void ServerWindow::appendSystem(const QString &text)
{
    appendLog("[系统] " + text);
}