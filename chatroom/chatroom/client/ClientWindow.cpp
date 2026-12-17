#include "ClientWindow.h"
#include "ui_ClientWindow.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <QDateTime>

ClientWindow::ClientWindow(QWidget *parent)
    : QWidget(parent), ui(new Ui::ClientWindow), m_socket(new QTcpSocket(this))
{
    ui->setupUi(this);
    ui->chatLayout->setStretch(0, 8);
    ui->chatLayout->setStretch(1, 2);
    ui->chatEdit->setReadOnly(true);
    ui->stackedWidget->setCurrentWidget(ui->loginPage);

    connect(ui->btnLogin, &QPushButton::clicked, this, &ClientWindow::doLogin);
    connect(ui->btnSend,  &QPushButton::clicked, this, &ClientWindow::sendChatMessage);
    connect(ui->btnExit,  &QPushButton::clicked, this, &ClientWindow::doLogout);
    connect(ui->editMsg,  &QLineEdit::returnPressed, this, &ClientWindow::sendChatMessage);

    connect(m_socket, &QTcpSocket::connected,    this, &ClientWindow::onConnected);
    connect(m_socket, &QTcpSocket::readyRead,    this, &ClientWindow::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientWindow::onDisconnected);
    connect(m_socket, &QAbstractSocket::errorOccurred,
            this, &ClientWindow::onSocketError);
}
ClientWindow::~ClientWindow() { delete ui; }

void ClientWindow::doLogin()
{
    if (m_socket->state() == QAbstractSocket::ConnectedState) return;

    m_myName = ui->editName->text().trimmed();
    if (m_myName.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入昵称");
        return;
    }

    m_socket->connectToHost(ui->editIp->text().trimmed(),
                            static_cast<quint16>(ui->spinPort->value()));
}

void ClientWindow::onConnected()
{
    QJsonObject login;
    login["type"] = "login";
    login["username"] = m_myName;
    sendJson(login);
}

void ClientWindow::onReadyRead()
{
    while (m_socket->canReadLine()) {
        QByteArray line = m_socket->readLine().trimmed();
        if (line.isEmpty()) continue;

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(line, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            continue;
        }
        parseJson(doc.object());
    }
}

void ClientWindow::parseJson(const QJsonObject &obj)
{
    const QString type = obj.value("type").toString();

    if (type == "login_ok") {
        m_loggedIn = true;
        ui->stackedWidget->setCurrentWidget(ui->chatPage);
        appendChat("已登录：" + obj.value("username").toString());
        return;
    }

    if (type == "userlist") {
        QStringList users;
        const QJsonArray arr = obj.value("users").toArray();
        for (const auto &v : arr) users << v.toString();
        setUserList(users);
        return;
    }

    if (type == "broadcast") {
        appendChat(QString("%1：%2")
                       .arg(obj.value("sender").toString(), obj.value("text").toString()));
        return;
    }

    if (type == "private") {
        appendChat(QString("[私聊] %1 → %2：%3")
                       .arg(obj.value("sender").toString(),
                            obj.value("target").toString(),
                            obj.value("text").toString()));
        return;
    }

    if (type == "system") {
        appendChat("[系统] " + obj.value("text").toString());
        return;
    }
}

void ClientWindow::sendChatMessage()
{
    if (!m_loggedIn) return;
    const QString text = ui->editMsg->text().trimmed();
    if (text.isEmpty()) return;

    QJsonObject obj;
    obj["type"] = "broadcast";
    obj["sender"] = m_myName;
    obj["text"] = text;
    sendJson(obj);

    ui->editMsg->clear();
}

void ClientWindow::doLogout()
{
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->disconnectFromHost();
    }
    m_loggedIn = false;
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    ui->userList->clear();
    ui->chatEdit->clear();
    appendChat("已退出聊天室");
}

void ClientWindow::onSocketError(QAbstractSocket::SocketError err)
{
    Q_UNUSED(err)
    if (m_loggedIn) {
        QMessageBox::warning(this, "连接错误", m_socket->errorString());
    } else {
        QMessageBox::warning(this, "连接失败", m_socket->errorString());
    }
}

void ClientWindow::onDisconnected()
{
    if (m_loggedIn) {
        m_loggedIn = false;
        QMessageBox::information(this, "提示", "与服务器的连接已断开");
        ui->stackedWidget->setCurrentWidget(ui->loginPage);
        ui->userList->clear();
    }
}

void ClientWindow::sendJson(const QJsonObject &obj)
{
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->write(QJsonDocument(obj).toJson(QJsonDocument::Compact)+"\n");
        m_socket->flush();
    }
}

void ClientWindow::appendChat(const QString &text)
{
    ui->chatEdit->append(QString("[%1] %2")
                             .arg(QDateTime::currentDateTime().toString("hh:mm:ss"), text));
}

void ClientWindow::setUserList(const QStringList &users)
{
    ui->userList->clear();
    ui->userList->addItems(users);
}