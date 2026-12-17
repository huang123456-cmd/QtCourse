#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QWidget>
#include "ChatServer.h"

namespace Ui { class ServerWindow; }

class ServerWindow : public QWidget
{
    Q_OBJECT
public:
    explicit ServerWindow(QWidget *parent = nullptr);
    ~ServerWindow();

private slots:
    void startServer();
    void stopServer();
    void appendLog(const QString &text);
    void updateUsers(const QStringList &users);
    void appendSystem(const QString &text);

private:
    Ui::ServerWindow *ui;
    ChatServer *m_server;
};

#endif