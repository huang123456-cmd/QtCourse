#include "ChatServer.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QHostAddress>

ChatServer::ChatServer(QObject *parent)
    : QTcpServer(parent), m_pool(new QThreadPool(this))
{
    m_pool->setMaxThreadCount(8);
}

bool ChatServer::start(quint16 port)
{
    return listen(QHostAddress::Any, port);
}

void ChatServer::stop()
{
    for (QTcpSocket *s : m_socketToName.keys()) {
        s->disconnectFromHost();
    }
    close();
}

QString ChatServer::nameOf(QTcpSocket *socket) const
{
    return m_socketToName.value(socket);
}

QTcpSocket *ChatServer::socketOf(const QString &name) const
{
    return m_nameToSocket.value(name, nullptr);
}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    QTcpSocket *socket = new QTcpSocket(this);
    socket->setSocketDescriptor(socketDescriptor);
    m_socketToName.insert(socket, QString());

    connect(socket, &QTcpSocket::readyRead, this, &ChatServer::onReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &ChatServer::onDisconnected);

    emit logMessage(QString("新 TCP 连接：%1:%2")
                        .arg(socket->peerAddress().toString())
                        .arg(socket->peerPort()));
}

void ChatServer::onReadyRead()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket) return;

    while (socket->canReadLine()) {
        QByteArray line = socket->readLine().trimmed();
        if (line.isEmpty()) continue;

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(line, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            emit logMessage("JSON 解析失败：" + err.errorString());
            continue;
        }

        QJsonObject obj = doc.object();
        emit logMessage("收到 JSON：" + QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact)));
        processObject(socket, obj);
    }
}

void ChatServer::processObject(QTcpSocket *socket, const QJsonObject &obj)
{
    const QString type = obj.value("type").toString();

    if (type == "login") {
        const QString name = obj.value("username").toString().trimmed();
        if (name.isEmpty()) return;

        if (m_nameToSocket.contains(name)) {
            QJsonObject reply;
            reply["type"] = "system";
            reply["text"] = "昵称已被占用，请更换";
            sendJson(socket, reply);
            return;
        }

        m_socketToName[socket] = name;
        m_nameToSocket[name] = socket;

        QJsonObject ok;
        ok["type"] = "login_ok";
        ok["username"] = name;
        sendJson(socket, ok);

        emit logMessage("用户登录：" + name);
        broadcastUserList();

        QJsonObject sys;
        sys["type"] = "system";
        sys["text"] = name + " 加入了聊天室";
        broadcastJson(sys);
        return;
    }

    if (type == "broadcast") {
        QJsonObject out;
        out["type"] = "broadcast";
        out["sender"] = obj.value("sender").toString();
        out["text"] = obj.value("text").toString();
        broadcastJson(out);
        return;
    }

    if (type == "private") {
        const QString target = obj.value("target").toString();
        QTcpSocket *dst = socketOf(target);
        if (!dst) {
            QJsonObject sys;
            sys["type"] = "system";
            sys["text"] = "用户 " + target + " 不在线";
            sendJson(socket, sys);
            return;
        }

        QJsonObject out;
        out["type"] = "private";
        out["sender"] = obj.value("sender").toString();
        out["target"] = target;
        out["text"] = obj.value("text").toString();

        sendJson(dst, out);
        if (dst != socket) sendJson(socket, out); // 发送方自己也看到私聊记录
        return;
    }
}

void ChatServer::onDisconnected()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket) return;

    const QString name = nameOf(socket);
    m_socketToName.remove(socket);
    if (!name.isEmpty()) m_nameToSocket.remove(name);
    socket->deleteLater();

    if (!name.isEmpty()) {
        emit logMessage("用户断开：" + name);
        QJsonObject sys;
        sys["type"] = "system";
        sys["text"] = name + " 已离开聊天室";
        broadcastJson(sys);
        broadcastUserList();
    }
}

void ChatServer::sendJson(QTcpSocket *socket, const QJsonObject &obj)
{
    if (!socket || socket->state() != QAbstractSocket::ConnectedState) return;
    socket->write(QJsonDocument(obj).toJson(QJsonDocument::Compact)+"\n");
    socket->flush();
}

void ChatServer::broadcastJson(const QJsonObject &obj, QTcpSocket *except)
{
    const QByteArray data = QJsonDocument(obj).toJson(QJsonDocument::Compact)+"\n";
    for (QTcpSocket *s : m_socketToName.keys()) {
        if (s == except) continue;
        if (s->state() == QAbstractSocket::ConnectedState){
            s->write(data);
            s->flush();
        }
    }
}

void ChatServer::broadcastUserList()
{
    QStringList users = m_nameToSocket.keys();

    QJsonArray arr;
    for (const QString &u : users) arr.append(u);

    QJsonObject obj;
    obj["type"] = "userlist";
    obj["users"] = arr;

    broadcastJson(obj);
    emit userListChanged(users);
}

void ClientReadTask::run()
{
    // 本任务不直接操作 socket 读写，仅做解析演示，保证对象归属清晰
    Q_UNUSED(m_server)
    Q_UNUSED(m_socket)
}