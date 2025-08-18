#include <QDebug>

#include "Shell_Interactive_ProcessPrivate.h"
#include "Shell_Interactive_Process.h"

Shell_Interactive_ProcessPrivate::Shell_Interactive_ProcessPrivate(Shell_Interactive_Process *q)
    : QObject{q}
    , q_ptr(q)
{
    connect(&m_Run, &QProcess::readyReadStandardOutput, this, &Shell_Interactive_ProcessPrivate::QProcess_Message);
    connect(&m_Run, &QProcess::readyReadStandardError, this, &Shell_Interactive_ProcessPrivate::QProcess_Message);
}

Shell_Interactive_ProcessPrivate::~Shell_Interactive_ProcessPrivate()
{
    Disconnect();
}

QString Shell_Interactive_ProcessPrivate::program() const
{
    return m_Run.program();
}

void Shell_Interactive_ProcessPrivate::setProgram(const QString& program)
{
    m_Run.setProgram(program);
}

QStringList Shell_Interactive_ProcessPrivate::arguments() const
{
    return m_Run.arguments();
}

void Shell_Interactive_ProcessPrivate::setArguments(const QStringList& arguments)
{
    m_Run.setArguments(arguments);
}

bool Shell_Interactive_ProcessPrivate::isRunning() const
{
    return (m_Run.state() == QProcess::Running);
}

QProcess::ExitStatus Shell_Interactive_ProcessPrivate::exitStatus() const
{
    return m_Run.exitStatus();
}

bool Shell_Interactive_ProcessPrivate::ShowErrorAsStandard() const
{
    return m_ShowErrorAsStandard;
}

void Shell_Interactive_ProcessPrivate::setShowErrorAsStandard(bool newShowErrorAsStandard)
{
    m_ShowErrorAsStandard = newShowErrorAsStandard;
}


void Shell_Interactive_ProcessPrivate::Connect()
{
    m_Run.start();
    m_Run.waitForStarted();
}

void Shell_Interactive_ProcessPrivate::Disconnect()
{
    if(m_Run.state() == QProcess::Running)
    {
        m_Run.kill();
        m_Run.waitForFinished();
        m_Run.close();
    }
}


void Shell_Interactive_ProcessPrivate::Send_Data(QByteArray Data)
{
    m_Run.write(Data.constData());
}


void Shell_Interactive_ProcessPrivate::QProcess_Message()
{
    QStringList stdoutLines = QString::fromLocal8Bit(m_Run.readAllStandardOutput()).split('\n', Qt::SkipEmptyParts);
    QStringList stderrLines = QString::fromLocal8Bit(m_Run.readAllStandardError()).split('\n', Qt::SkipEmptyParts);

    for (const QString &line : std::as_const(stdoutLines)) {
        QString trimmed = line.trimmed();
        if (!trimmed.isEmpty()) {
            qDebug() << "QProcess_Message:" << trimmed;
            emit q_ptr->Data_Ready(trimmed);
        }
    }

    for (const QString &line : std::as_const(stderrLines)) {
        QString trimmed = line.trimmed();
        if (!trimmed.isEmpty()) {
            qDebug() << "QProcess_Message Error:" << trimmed;
            emit q_ptr->Error_Message(trimmed);
            if (m_ShowErrorAsStandard)
                emit q_ptr->Data_Ready(trimmed);
        }
    }
}
