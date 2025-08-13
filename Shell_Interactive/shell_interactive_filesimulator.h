// shell_interactive_filesimulator.h
#ifndef SHELL_INTERACTIVE_FILESIMULATOR_H
#define SHELL_INTERACTIVE_FILESIMULATOR_H

#include <QStringList>
#include <QTimer>

#include "shell_interactive.h"

class SHELL_INTERACTIVE_EXPORT Shell_Interactive_FileSimulator : public Shell_Interactive
{
	Q_OBJECT

public:
	explicit Shell_Interactive_FileSimulator(QObject* parent = nullptr);
	~Shell_Interactive_FileSimulator();

	void setProgram(const QString& program) override;
	QString program() const override;

	void setArguments(const QStringList& arguments) override;
	QStringList arguments() const override;

	void Connect() override;
	void Disconnect() override;

	void Send_Data(QByteArray Data) override;
	bool isRunning() const override;

	void setSimulateDelay(int ms);
	bool load();

private slots:
	void sendNextLine();

private:
	QString m_filePath;
	QStringList m_args;
	bool m_running = false;

	QStringList m_lines;
	int m_currentIndex = 0;
	int m_delayMs = 0;

	QTimer m_timer;
};

#endif // SHELL_INTERACTIVE_FILESIMULATOR_H
