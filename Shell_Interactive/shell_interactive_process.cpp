#include <QDebug>
#include <QObject>

#include "shell_interactive_process.h"
#include "Private/shell_interactive_process_private.h"

Shell_Interactive_Process::Shell_Interactive_Process(QObject* parent)
: Shell_Interactive(parent)
, d(new Shell_Interactive_Process_Private(this))
{

}

Shell_Interactive_Process::~Shell_Interactive_Process()
{
	delete d;
}


QString Shell_Interactive_Process::program() const
{
	return d->program();
}

void Shell_Interactive_Process::setProgram(const QString& program)
{
	d->setProgram(program);
}

QStringList Shell_Interactive_Process::arguments() const
{
	return d->arguments();
}

void Shell_Interactive_Process::setArguments(const QStringList& arguments)
{
	d->setArguments(arguments);
}

bool Shell_Interactive_Process::isRunning() const
{
	return d->isRunning();
}

QProcess::ExitStatus Shell_Interactive_Process::exitStatus() const
{
	return d->exitStatus();
}

bool Shell_Interactive_Process::ShowErrorAsStandard() const
{
	return d->ShowErrorAsStandard();
}

void Shell_Interactive_Process::setShowErrorAsStandard(bool newShowErrorAsStandard)
{
	d->setShowErrorAsStandard(newShowErrorAsStandard);
}


void Shell_Interactive_Process::Connect()
{
	d->Connect();
}

void Shell_Interactive_Process::Disconnect()
{
	d->Disconnect();
}


void Shell_Interactive_Process::Send_Data(QByteArray Data)
{
	d->Send_Data(Data);
}
