#ifndef CLIENTWINDOW_H
#define CLIENTWINDOW_H

#include <QWidget>
#include <QTcpSocket>

namespace Ui { class ClientWindow; }

class ClientWindow : public QWidget
{
    Q_OBJECT
public:
    explicit ClientWindow(QWidget *parent = nullptr);
    ~ClientWindow();

private slots:
    void doLogin();
    void onConnected();
    void onReadyRead();
    void onSocketError(QAbstractSocket::SocketError err);
    void onDisconnected();
    void sendChatMessage();
    void doLogout();

private:
    void parseJson(const QJsonObject &obj);
    void sendJson(const QJsonObject &obj);
    void appendChat(const QString &text);
    void setUserList(const QStringList &users);

    Ui::ClientWindow *ui;
    QTcpSocket *m_socket;
    QString m_myName;
    bool m_loggedIn = false;
};

#endif