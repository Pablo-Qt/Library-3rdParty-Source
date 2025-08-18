#ifndef SHELL_INTERACTIVE_PROCESS_PRIVATE_H
#define SHELL_INTERACTIVE_PROCESS_PRIVATE_H

#include <QObject>
#include <QProcess>

#include "Shell_Interactive_Process.h"

class Shell_Interactive_Process;
class Shell_Interactive_ProcessPrivate : public QObject
{
	Q_OBJECT
public:
    explicit Shell_Interactive_ProcessPrivate(Shell_Interactive_Process* q);

    ~Shell_Interactive_ProcessPrivate();


	QString program() const;
	void setProgram(const QString &program);

	QStringList arguments() const;
	void setArguments(const QStringList &arguments);

	bool ShowErrorAsStandard() const;
	void setShowErrorAsStandard(bool newShowErrorAsStandard);

	QProcess::ExitStatus exitStatus() const;

	bool isRunning() const;

public slots:
	void Connect();

	void Disconnect();

	void Send_Data(QByteArray Data);

private slots:
	void QProcess_Message();

private:
	Shell_Interactive_Process*				q_ptr;
    QProcess								m_Run;

    bool									m_ShowErrorAsStandard;
    Q_DECLARE_PUBLIC(Shell_Interactive_Process)
};

#endif // SHELL_INTERACTIVE_PROCESS_PRIVATE_H
