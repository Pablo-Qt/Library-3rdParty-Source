
#include "Process_StatePrivate.h"

Process_StatePrivate::Process_StatePrivate(Shell_Interactive* shell, Process_State* q)
    : QObject(q)
    , q_ptr(q)
    , m_shell(shell)
{

}

Process_StatePrivate::Process_StatePrivate(Shell_Interactive *shell, ulong timeOut, Process_State* q)
    : QObject(q)
    , q_ptr(q)
    , m_shell(shell)
{
    m_Timer.setSingleShot(true);
    connect(&m_Timer, &QTimer::timeout, this, &Process_StatePrivate::timeoutEvent);
    m_Timer.setInterval(timeOut);
}

Process_StatePrivate::~Process_StatePrivate()
{

}

void Process_StatePrivate::timeoutEvent()
{
    Q_Q(Process_State);
    emit q->taskTimeout();
}

void Process_StatePrivate::setFunction(std::function<Process_State::switchState (const QString &)> handler)
{
    m_Function = std::move(handler);
}

void Process_StatePrivate::setStart(std::function<void ()> handler)
{
    m_Start = std::move(handler);
}

void Process_StatePrivate::on_Succeeded(QAbstractState *success)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskSucceeded, success);
}

void Process_StatePrivate::on_Fail(QAbstractState *fail)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskFailed, fail);
}

void Process_StatePrivate::on_Timeout(QAbstractState *timeout)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskTimeout, timeout);
}

void Process_StatePrivate::on_User1(QAbstractState *user1)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser1, user1);
}

void Process_StatePrivate::on_User2(QAbstractState *user2)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser2, user2);
}

void Process_StatePrivate::on_User3(QAbstractState *user3)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser3, user3);
}

void Process_StatePrivate::on_User4(QAbstractState *user4)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser4, user4);
}

void Process_StatePrivate::on_User5(QAbstractState *user5)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser5, user5);
}

void Process_StatePrivate::on_User6(QAbstractState *user6)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser6, user6);
}

void Process_StatePrivate::on_User7(QAbstractState *user7)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser7, user7);
}

void Process_StatePrivate::on_User8(QAbstractState *user8)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser8, user8);
}

void Process_StatePrivate::on_User9(QAbstractState *user9)
{
    Q_Q(Process_State);
    q->addTransition(q, &Process_State::taskUser9, user9);
}


void Process_StatePrivate::handleLine(const QString &line)
{
    Q_Q(Process_State);
    qDebug() << "[" << objectName()<< "] Received line:" << line;

    m_Timer.start(m_Timer.interval());

    if (m_Function) {
        Process_State::SWITCH_STATE result = m_Function(line);
        switch (result) {
        case Process_State::STATE_SUCCESS:
            emit q->taskSucceeded();
            break;
        case Process_State::STATE_FAIL:
            emit q->taskFailed();
            break;
        case Process_State::STATE_USER1:
            emit q->taskUser1();
            break;
        case Process_State::STATE_USER2:
            emit q->taskUser2();
            break;
        case Process_State::STATE_USER3:
            emit q->taskUser3();
            break;
        case Process_State::STATE_USER4:
            emit q->taskUser4();
            break;
        case Process_State::STATE_USER5:
            emit q->taskUser5();
            break;
        case Process_State::STATE_USER6:
            emit q->taskUser6();
            break;
        case Process_State::STATE_USER7:
            emit q->taskUser7();
            break;
        case Process_State::STATE_USER8:
            emit q->taskUser8();
            break;
        case Process_State::STATE_USER9:
            emit q->taskUser9();
            break;
        default:
            break;
        }
    }
}


void Process_StatePrivate::onEntry(QEvent *event)
{
    Q_UNUSED(event);

    qDebug() << "[" << objectName()<< "] Entered";
    if (m_shell) {
        connect(m_shell, &Shell_Interactive::Data_Ready,
                this, &Process_StatePrivate::handleLine, Qt::UniqueConnection);
    }

    m_Timer.start(m_Timer.interval());

    if(m_Start)
        m_Start();
}

void Process_StatePrivate::onExit(QEvent *event)
{
    Q_UNUSED(event);

    m_Timer.stop();

    qDebug() << "[" << objectName()<< "] Exited";
    if (m_shell) {
        disconnect(m_shell, &Shell_Interactive::Data_Ready,
                   this, &Process_StatePrivate::handleLine);
    }
}

