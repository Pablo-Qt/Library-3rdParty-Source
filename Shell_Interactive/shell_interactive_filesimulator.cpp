#include <QFile>
#include <QTextStream>
#include <QDebug>

#include "shell_interactive_filesimulator.h"

Shell_Interactive_FileSimulator::Shell_Interactive_FileSimulator(QObject* parent)
: Shell_Interactive(parent)
,m_lines(QStringList())
{
	connect(&m_timer, &QTimer::timeout, this, &Shell_Interactive_FileSimulator::sendNextLine);
}

Shell_Interactive_FileSimulator::~Shell_Interactive_FileSimulator()
{
	Disconnect();
}

void Shell_Interactive_FileSimulator::setProgram(const QString& path)
{
	m_filePath = path;
}

QString Shell_Interactive_FileSimulator::program() const
{
	return m_filePath;
}

void Shell_Interactive_FileSimulator::setArguments(const QStringList& arguments)
{
	m_args = arguments;
}

QStringList Shell_Interactive_FileSimulator::arguments() const
{
	return m_args;
}

bool Shell_Interactive_FileSimulator::isRunning() const
{
	return m_running;
}

void Shell_Interactive_FileSimulator::setSimulateDelay(int ms)
{
	m_delayMs = ms;
}

void Shell_Interactive_FileSimulator::Connect()
{
	m_running = true;
}

void Shell_Interactive_FileSimulator::Disconnect()
{
	m_timer.stop();
	m_running = false;
}

void Shell_Interactive_FileSimulator::Send_Data(QByteArray Data)
{
	QString filename = QString::fromUtf8(Data).trimmed();

	m_lines.clear();
	m_currentIndex = 0;

	QFile file(filename);
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
		emit Error_Message("Failed to open file: " + filename);
		return;
	}

	QTextStream in(&file);
	while (!in.atEnd()) {
		m_lines << in.readLine();
	}

	file.close();
	qDebug() << "[Simulator] Loaded file:" << filename << ", total lines:" << m_lines.size();

	if (m_delayMs > 0) {
		m_timer.start(m_delayMs);
	} else {
		for (const QString& line : m_lines)
			emit Data_Ready(line);
	}
}

void Shell_Interactive_FileSimulator::sendNextLine()
{
	if (m_currentIndex < m_lines.size()) {
		emit Data_Ready(m_lines[m_currentIndex]);
		m_currentIndex++;
	} else {
		m_timer.stop();
		m_running = false;
	}
}
