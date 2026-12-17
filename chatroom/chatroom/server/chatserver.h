#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QMap>
#include <QJsonObject>
#include <QThreadPool>
#include <QRunnable>

class ChatServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit ChatServer(QObject *parent = nullptr);
    bool start(quint16 port);
    void stop();

signals:
    void logMessage(const QString &text);
    void userListChanged(const QStringList &users);
    void systemMessage(const QString &text);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private slots:
    void onReadyRead();
    void onDisconnected();

private:
    void processObject(QTcpSocket *socket, const QJsonObject &obj);
    void sendJson(QTcpSocket *socket, const QJsonObject &obj);
    void broadcastJson(const QJsonObject &obj, QTcpSocket *except = nullptr);
    void broadcastUserList();
    QString nameOf(QTcpSocket *socket) const;
    QTcpSocket *socketOf(const QString &name) const;

    QMap<QTcpSocket *, QString> m_socketToName;
    QMap<QString, QTcpSocket *> m_nameToSocket;
    QThreadPool *m_pool;
};

// 线程池任务：只解析，不碰 UI，不碰 socket 写操作
class ClientReadTask : public QRunnable
{
public:
    ClientReadTask(ChatServer *server, QTcpSocket *socket)
        : m_server(server), m_socket(socket) {}

    void run() override;

private:
    ChatServer *m_server;
    QTcpSocket *m_socket;
};

#endif