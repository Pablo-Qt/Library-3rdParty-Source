#ifndef PROCESS_STATE_PRIVATE_H
#define PROCESS_STATE_PRIVATE_H

#include <QObject>
#include <QState>
#include <QStateMachine>
#include <QTimer>

#include "Process_state.h"
#include "shell_interactive.h"

class Process_State_Private : public QObject
{
	Q_OBJECT
public:
	explicit Process_State_Private(Shell_Interactive* shell, Process_State* q_ptr);
	explicit Process_State_Private(Shell_Interactive* shell, ulong timeOut, Process_State* q_ptr);
	~Process_State_Private();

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
	Process_State*						q;
	Shell_Interactive*				m_shell = nullptr;
	std::function<Process_State::switchState(const QString &)>
	m_Function;
	std::function<void(void)>	m_Start;
	QTimer										m_Timer;

};

#endif // PROCESS_STATE_PRIVATE_H
