#include <QDebug>
#include <QAbstractState>
#include <QSignalTransition>


#include "Process_state.h"
#include "Private/process_state_private.h"

Process_State::Process_State(QString name, Shell_Interactive* shell, QState* parent)
    : QState(parent)
    , d(std::make_unique<Process_State_Private>(shell, this))
{
    d->setObjectName(name);
}

Process_State::Process_State(QString name, Shell_Interactive* shell, ulong timeOut, QState* parent)
    : QState(parent)
    , d(std::make_unique<Process_State_Private>(shell, timeOut, this))
{
    d->setObjectName(name);
}

Process_State::~Process_State()
{

}

void Process_State::setFunction(std::function<switchState (const QString &)> handler)
{
    d->setFunction(std::move(handler));
}

void Process_State::setStart(std::function<void ()> handler)
{
    d->setStart(std::move(handler));
}

void Process_State::on_Succeeded(QAbstractState *success)
{
    d->on_Succeeded(success);
}

void Process_State::on_Fail(QAbstractState *fail)
{
    d->on_Fail(fail);
}

void Process_State::on_Timeout(QAbstractState *timeout)
{
    d->on_Timeout(timeout);
}

void Process_State::on_User1(QAbstractState *user1)
{
    d->on_User1(user1);
}

void Process_State::on_User2(QAbstractState *user2)
{
    d->on_User2(user2);
}

void Process_State::on_User3(QAbstractState *user3)
{
    d->on_User3(user3);
}

void Process_State::on_User4(QAbstractState *user4)
{
    d->on_User4(user4);
}

void Process_State::on_User5(QAbstractState *user5)
{
    d->on_User5(user5);
}

void Process_State::on_User6(QAbstractState *user6)
{
    d->on_User6(user6);
}

void Process_State::on_User7(QAbstractState *user7)
{
    d->on_User7(user7);
}

void Process_State::on_User8(QAbstractState *user8)
{
    d->on_User8(user8);
}

void Process_State::on_User9(QAbstractState *user9)
{
    d->on_User9(user9);
}

void Process_State::onEntry(QEvent *event)
{
    d->onEntry(event);
}

void Process_State::onExit(QEvent *event)
{
    d->onExit(event);
}


