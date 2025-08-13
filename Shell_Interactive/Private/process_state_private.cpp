
#include "process_state_private.h"

Process_State_Private::Process_State_Private(Shell_Interactive* shell, Process_State* q_ptr)
: QObject(q_ptr)
, q(q_ptr)
, m_shell(shell)
{

}

Process_State_Private::Process_State_Private(Shell_Interactive *shell, ulong timeOut, Process_State *q_ptr)
: QObject(q_ptr)
, q(q_ptr)
, m_shell(shell)
{
	m_Timer.setSingleShot(true);
	connect(&m_Timer, &QTimer::timeout, this, &Process_State_Private::timeoutEvent);
	m_Timer.setInterval(timeOut);
}

Process_State_Private::~Process_State_Private()
{

}

void Process_State_Private::timeoutEvent()
{
	emit q->taskTimeout();
}

void Process_State_Private::setFunction(std::function<Process_State::switchState (const QString &)> handler)
{
	m_Function = std::move(handler);
}

void Process_State_Private::setStart(std::function<void ()> handler)
{
	m_Start = std::move(handler);
}

void Process_State_Private::on_Succeeded(QAbstractState *success)
{
	q->addTransition(q, &Process_State::taskSucceeded, success);
}

void Process_State_Private::on_Fail(QAbstractState *fail)
{
	q->addTransition(q, &Process_State::taskFailed, fail);
}

void Process_State_Private::on_Timeout(QAbstractState *timeout)
{
	q->addTransition(q, &Process_State::taskTimeout, timeout);
}

void Process_State_Private::on_User1(QAbstractState *user1)
{
	q->addTransition(q, &Process_State::taskUser1, user1);
}

void Process_State_Private::on_User2(QAbstractState *user2)
{
	q->addTransition(q, &Process_State::taskUser2, user2);
}

void Process_State_Private::on_User3(QAbstractState *user3)
{
	q->addTransition(q, &Process_State::taskUser3, user3);
}

void Process_State_Private::on_User4(QAbstractState *user4)
{
	q->addTransition(q, &Process_State::taskUser4, user4);
}

void Process_State_Private::on_User5(QAbstractState *user5)
{
	q->addTransition(q, &Process_State::taskUser5, user5);
}

void Process_State_Private::on_User6(QAbstractState *user6)
{
	q->addTransition(q, &Process_State::taskUser6, user6);
}

void Process_State_Private::on_User7(QAbstractState *user7)
{
	q->addTransition(q, &Process_State::taskUser7, user7);
}

void Process_State_Private::on_User8(QAbstractState *user8)
{
	q->addTransition(q, &Process_State::taskUser8, user8);
}

void Process_State_Private::on_User9(QAbstractState *user9)
{
	q->addTransition(q, &Process_State::taskUser9, user9);
}


void Process_State_Private::handleLine(const QString &line)
{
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


void Process_State_Private::onEntry(QEvent *event)
{
	Q_UNUSED(event);

	qDebug() << "[" << objectName()<< "] Entered";
	if (m_shell) {
		connect(m_shell, &Shell_Interactive::Data_Ready,
		this, &Process_State_Private::handleLine, Qt::UniqueConnection);
	}

	m_Timer.start(m_Timer.interval());

	if(m_Start)
		m_Start();
}

void Process_State_Private::onExit(QEvent *event)
{
	Q_UNUSED(event);

	m_Timer.stop();

	qDebug() << "[" << objectName()<< "] Exited";
	if (m_shell) {
		disconnect(m_shell, &Shell_Interactive::Data_Ready,
		this, &Process_State_Private::handleLine);
	}
}

