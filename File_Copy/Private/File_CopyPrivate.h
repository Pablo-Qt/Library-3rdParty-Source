#ifndef FILE_COPYPRIVATE_H
#define FILE_COPYPRIVATE_H

#include <QObject>
#include <QThread>
#include <QPointer>
#include <QString>

class File_Copy;
class File_Copy_Worker;
class File_CopyPrivate : public QObject
{
    Q_OBJECT
public:
    explicit File_CopyPrivate(File_Copy *q);
    ~File_CopyPrivate();

    QString source() const;
    void setSource(const QString &source);

    QString destination() const;
    void setDestination(const QString &destination);

    bool overwrite() const;
    void setOverwrite(bool overwrite);

    qint64 fileSize() const;

    bool ready() const;

public slots:
    void copy();
    void cancel();

private slots:
    void onWorkerProgress(qint64 bytesCopied, qint64 totalBytes);
    void onWorkerFinished(bool status);
    void onWorkerError(const QString &msg);

    void prepare();

private:
    File_Copy*              q_ptr; // back-reference to public API for emitting signals
    QThread                 m_workerThread;
    File_Copy_Worker*       m_worker;

    QString                 m_source;
    QString                 m_destination;
    bool                    m_overwrite;
    qint64                  m_fileSize;
    bool                    m_ready;

    Q_DECLARE_PUBLIC(File_Copy)
};

#endif // FILE_COPYPRIVATE_H
