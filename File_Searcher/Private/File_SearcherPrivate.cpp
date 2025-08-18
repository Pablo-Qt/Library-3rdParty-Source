#include <QDebug>
#include <QMetaObject>

#include "File_SearcherPrivate.h"
#include "File_Searcher.h"
#include "File_Searcher_Worker.h"

File_SearcherPrivate::File_SearcherPrivate(File_Searcher* q)
    : QObject(q)
    , q_ptr(q)
    , m_searchForFiles(false)
{

}

File_SearcherPrivate::~File_SearcherPrivate()
{
    stopSearch();
    if (m_thread)
        m_thread->wait();
}

void File_SearcherPrivate::startSearch(const QString& path, const QString& pattern)
{
    stopSearch();  // 避免重啟

    m_path = path;
    m_pattern = pattern;

    m_thread = new QThread();
    m_worker = new File_Searcher_Worker();

    m_worker->moveToThread(m_thread);

    // 訊號轉接
    connect(m_worker, &File_Searcher_Worker::fileFound,
            q_ptr, &File_Searcher::fileFound);
    connect(m_worker, &File_Searcher_Worker::searchFinished,
            q_ptr, &File_Searcher::searchFinished);

    connect(m_thread, &QThread::started,
            this, &File_SearcherPrivate::do_job);
    connect(m_worker, &File_Searcher_Worker::searchFinished,
            m_thread, &QThread::quit);
    connect(m_thread, &QThread::finished,
            this, &File_SearcherPrivate::cleanup);

    m_thread->start();
}

void File_SearcherPrivate::stopSearch()
{
    if (m_thread && m_thread->isRunning()) {
        m_thread->requestInterruption();
        m_thread->quit();
        m_thread->wait();
        cleanup();  // 強制釋放資源
    }
}

void File_SearcherPrivate::do_job()
{
    QMetaObject::invokeMethod(m_worker, "doSearch",
                              Qt::QueuedConnection,
                              Q_ARG(QString, m_path),
                              Q_ARG(QString, m_pattern),
                              Q_ARG(bool, m_searchForFiles));
}

void File_SearcherPrivate::cleanup()
{
    if (m_worker) {
        m_worker->deleteLater();
        m_worker = nullptr;
    }
    if (m_thread) {
        m_thread->deleteLater();
        m_thread = nullptr;
    }
}

bool File_SearcherPrivate::searchForFiles() const
{
    return m_searchForFiles;
}

void File_SearcherPrivate::setSearchForFiles(bool newSearchForFiles)
{
    m_searchForFiles = newSearchForFiles;
}
