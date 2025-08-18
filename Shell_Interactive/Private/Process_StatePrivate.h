#ifndef PROCESS_STATE_PRIVATE_H
#define PROCESS_STATE_PRIVATE_H

#include <QObject>
#include <QState>
#include <QStateMachine>
#include <QTimer>

#include "Process_State.h"
#include "Shell_Interactive.h"

class Process_StatePrivate : public QObject
{
    Q_OBJECT
public:
    explicit Process_StatePrivate(Shell_Interactive* shell, Process_State* q);
    explicit Process_StatePrivate(Shell_Interactive* shell, ulong timeOut, Process_State* q);
    ~Process_StatePrivate();

    void setFunction(std::function<Process_State::switchState(const QString &)> handler);
    void setStart(std::function<void(void)> handler);

public slots:
    void on_Succeeded(QAbstractState* success);
    void on_Fail(QAbstractState* fail);
    void on_Timeout(QAbstractState* timeout);
    void on_User1(QAbstractState* user1);
    void on_User2(QAbstractState* user2);
    void on_User3(QAbstractState* user3);
    void on_User4(QAbstractState* user4);
    void on_User5(QAbstractState* user5);
    void on_User6(QAbstractState* user6);
    void on_User7(QAbstractState* user7);
    void on_User8(QAbstractState* user8);
    void on_User9(QAbstractState* user9);

    void onEntry(QEvent *event);
    void onExit(QEvent *event);

private slots:
    void handleLine(const QString &line);
    void timeoutEvent();

private:
    Process_State*						q_ptr;
    Shell_Interactive*				m_shell = nullptr;
    std::function<Process_State::switchState(const QString &)>
        m_Function;
    std::function<void(void)>	m_Start;
    QTimer										m_Timer;

    Q_DECLARE_PUBLIC(Process_State)
};

#endif // PROCESS_STATE_PRIVATE_H
