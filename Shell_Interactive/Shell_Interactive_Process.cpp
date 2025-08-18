#include <QDebug>
#include <QObject>

#include "Shell_Interactive_Process.h"
#include "Private/Shell_Interactive_ProcessPrivate.h"

Shell_Interactive_Process::Shell_Interactive_Process(QObject* parent)
    : Shell_Interactive(parent)
    , d_ptr(new Shell_Interactive_ProcessPrivate(this))
{

}

Shell_Interactive_Process::~Shell_Interactive_Process()
{
}


QString Shell_Interactive_Process::program() const
{
    Q_D(const Shell_Interactive_Process);
    return d->program();
}

void Shell_Interactive_Process::setProgram(const QString& program)
{
    Q_D(Shell_Interactive_Process);
    d->setProgram(program);
}

QStringList Shell_Interactive_Process::arguments() const
{
    Q_D(const Shell_Interactive_Process);
    return d->arguments();
}

void Shell_Interactive_Process::setArguments(const QStringList& arguments)
{
    Q_D(Shell_Interactive_Process);
    d->setArguments(arguments);
}

bool Shell_Interactive_Process::isRunning() const
{
    Q_D(const Shell_Interactive_Process);
    return d->isRunning();
}

QProcess::ExitStatus Shell_Interactive_Process::exitStatus() const
{
    Q_D(const Shell_Interactive_Process);
    return d->exitStatus();
}

bool Shell_Interactive_Process::ShowErrorAsStandard() const
{
    Q_D(const Shell_Interactive_Process);
    return d->ShowErrorAsStandard();
}

void Shell_Interactive_Process::setShowErrorAsStandard(bool newShowErrorAsStandard)
{
    Q_D(Shell_Interactive_Process);
    d->setShowErrorAsStandard(newShowErrorAsStandard);
}


void Shell_Interactive_Process::Connect()
{
    Q_D(Shell_Interactive_Process);
    d->Connect();
}

void Shell_Interactive_Process::Disconnect()
{
    Q_D(Shell_Interactive_Process);
    d->Disconnect();
}


void Shell_Interactive_Process::Send_Data(QByteArray Data)
{
    Q_D(Shell_Interactive_Process);
    d->Send_Data(Data);
}
