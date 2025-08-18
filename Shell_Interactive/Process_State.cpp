#include <QDebug>
#include <QAbstractState>
#include <QSignalTransition>


#include "Process_State.h"
#include "Private/Process_StatePrivate.h"

Process_State::Process_State(QString name, Shell_Interactive* shell, QState* parent)
    : QState(parent)
    , d_ptr(new Process_StatePrivate(shell, this))
{
    Q_D(Process_State);
    d->setObjectName(name);
}

Process_State::Process_State(QString name, Shell_Interactive* shell, ulong timeOut, QState* parent)
    : QState(parent)
    , d_ptr(new Process_StatePrivate(shell, timeOut, this))
{
    Q_D(Process_State);
    d->setObjectName(name);
}

Process_State::~Process_State()
{

}

void Process_State::setFunction(std::function<switchState (const QString &)> handler)
{
    Q_D(Process_State);
    d->setFunction(std::move(handler));
}

void Process_State::setStart(std::function<void ()> handler)
{
    Q_D(Process_State);
    d->setStart(std::move(handler));
}

void Process_State::on_Succeeded(QAbstractState *success)
{
    Q_D(Process_State);
    d->on_Succeeded(success);
}

void Process_State::on_Fail(QAbstractState *fail)
{
    Q_D(Process_State);
    d->on_Fail(fail);
}

void Process_State::on_Timeout(QAbstractState *timeout)
{
    Q_D(Process_State);
    d->on_Timeout(timeout);
}

void Process_State::on_User1(QAbstractState *user1)
{
    Q_D(Process_State);
    d->on_User1(user1);
}

void Process_State::on_User2(QAbstractState *user2)
{
    Q_D(Process_State);
    d->on_User2(user2);
}

void Process_State::on_User3(QAbstractState *user3)
{
    Q_D(Process_State);
    d->on_User3(user3);
}

void Process_State::on_User4(QAbstractState *user4)
{
    Q_D(Process_State);
    d->on_User4(user4);
}

void Process_State::on_User5(QAbstractState *user5)
{
    Q_D(Process_State);
    d->on_User5(user5);
}

void Process_State::on_User6(QAbstractState *user6)
{
    Q_D(Process_State);
    d->on_User6(user6);
}

void Process_State::on_User7(QAbstractState *user7)
{
    Q_D(Process_State);
    d->on_User7(user7);
}

void Process_State::on_User8(QAbstractState *user8)
{
    Q_D(Process_State);
    d->on_User8(user8);
}

void Process_State::on_User9(QAbstractState *user9)
{
    Q_D(Process_State);
    d->on_User9(user9);
}

void Process_State::onEntry(QEvent *event)
{
    Q_D(Process_State);
    d->onEntry(event);
}

void Process_State::onExit(QEvent *event)
{
    Q_D(Process_State);
    d->onExit(event);
}


