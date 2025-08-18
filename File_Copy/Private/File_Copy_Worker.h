#ifndef FILE_COPY_WORKER_H
#define FILE_COPY_WORKER_H

#include <QObject>
#include <QString>
#include <atomic>

class File_Copy_Worker : public QObject
{
    Q_OBJECT
public:
    explicit File_Copy_Worker(QObject *parent = nullptr);

public slots:
    void copy(const QString &source, const QString &destination, bool overwrite);
    void cancel();

signals:
    void progress(qint64 bytesCopied, qint64 totalBytes);
    void finished(bool status);
    void error(const QString &message);

private:
    std::atomic<bool> m_cancelRequested;

};

#endif // FILE_COPY_WORKER_H
