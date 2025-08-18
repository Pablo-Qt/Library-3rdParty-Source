#include <QFileInfo>
#include <QMetaObject>
#include <QFile>

#include "File_CopyPrivate.h"
#include "File_Copy.h"
#include "File_Copy_Worker.h"

File_CopyPrivate::File_CopyPrivate(File_Copy *q)
    : QObject(q)
    , q_ptr(q)
    , m_worker(nullptr)
    , m_overwrite(false)
    , m_fileSize(0)
    , m_ready(false)
{
    m_worker = new File_Copy_Worker();
    m_worker->moveToThread(&m_workerThread);

    // Connect worker -> public signals using new syntax
    connect(m_worker, &File_Copy_Worker::progress,
            this, &File_CopyPrivate::onWorkerProgress);
    connect(m_worker, &File_Copy_Worker::finished,
            this, &File_CopyPrivate::onWorkerFinished);
    connect(m_worker, &File_Copy_Worker::error,
            this, &File_CopyPrivate::onWorkerError);

    // Ensure proper cleanup when thread finishes
    connect(&m_workerThread, &QThread::finished,
            m_worker, &QObject::deleteLater);

    m_workerThread.start();
}

File_CopyPrivate::~File_CopyPrivate()
{
    // Ask worker to stop and wait for thread to finish
    if (m_worker) {
        QMetaObject::invokeMethod(m_worker, "cancel", Qt::QueuedConnection);
    }
    m_workerThread.quit();
    m_workerThread.wait();
}

QString File_CopyPrivate::source() const
{
    return m_source;
}
void File_CopyPrivate::setSource(const QString &source)
{
    m_source = source;
    prepare();
}

QString File_CopyPrivate::destination() const
{
    return m_destination;
}
void File_CopyPrivate::setDestination(const QString &destination)
{
    m_destination = destination;
    prepare();
}

bool File_CopyPrivate::overwrite() const
{
    return m_overwrite;
}
void File_CopyPrivate::setOverwrite(bool overwrite)
{
    m_overwrite = overwrite;
    prepare();
}

qint64 File_CopyPrivate::fileSize() const
{
    return m_fileSize;
}

bool File_CopyPrivate::ready() const
{
    return m_ready;
}


void File_CopyPrivate::copy()
{
    if(!m_worker) return;
    if(!m_ready) return;

    // Forward to worker in its own thread
    QMetaObject::invokeMethod(m_worker, "copy", Qt::QueuedConnection,
                              Q_ARG(QString, m_source),
                              Q_ARG(QString, m_destination),
                              Q_ARG(bool, m_overwrite));
}

void File_CopyPrivate::cancel()
{
    if (!m_worker) return;
    QMetaObject::invokeMethod(m_worker, "cancel", Qt::QueuedConnection);
}


void File_CopyPrivate::onWorkerProgress(qint64 bytesCopied, qint64 totalBytes)
{
    Q_Q(File_Copy);
    emit q->progress(bytesCopied, totalBytes);
}

void File_CopyPrivate::onWorkerFinished(bool status)
{
    Q_Q(File_Copy);
    emit q->finished(status);
}

void File_CopyPrivate::onWorkerError(const QString &msg)
{
    Q_Q(File_Copy);
    emit q->error(msg);
}


void File_CopyPrivate::prepare()
{
    m_ready = false;

    QFileInfo srcInfo(m_source);
    if (!srcInfo.exists() || !srcInfo.isFile())
    {
        m_fileSize = 0;
        return;
    }
    m_fileSize = srcInfo.size();

    QFileInfo dstInfo(m_destination);
    if (dstInfo.exists() && !m_overwrite) {
        return;
    }

    m_ready = true;
}
