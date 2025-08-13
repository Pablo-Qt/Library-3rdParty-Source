#include <QDebug>
#include <QMetaObject>

#include "file_searcher.h"
#include "file_searcher_private.h"
#include "file_searcher_worker.h"

File_Searcher_Private::File_Searcher_Private(File_Searcher* q)
: QObject(q)
, q_ptr(q)
    , m_searchForFiles(false)
{

}

File_Searcher_Private::~File_Searcher_Private()
{
	stopSearch();
	if (m_thread)
		m_thread->wait();
}

void File_Searcher_Private::startSearch(const QString& path, const QString& pattern)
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
	this, &File_Searcher_Private::do_job);
	connect(m_worker, &File_Searcher_Worker::searchFinished,
	m_thread, &QThread::quit);
	connect(m_thread, &QThread::finished,
	this, &File_Searcher_Private::cleanup);

	m_thread->start();
}

void File_Searcher_Private::stopSearch()
{
	if (m_thread && m_thread->isRunning()) {
		m_thread->requestInterruption();
		m_thread->quit();
		m_thread->wait();
		cleanup();  // 強制釋放資源
	}
}

void File_Searcher_Private::do_job()
{
	QMetaObject::invokeMethod(m_worker, "doSearch",
	Qt::QueuedConnection,
	Q_ARG(QString, m_path),
    Q_ARG(QString, m_pattern),
    Q_ARG(bool, m_searchForFiles));
}

void File_Searcher_Private::cleanup()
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

bool File_Searcher_Private::searchForFiles() const
{
    return m_searchForFiles;
}

void File_Searcher_Private::setSearchForFiles(bool newSearchForFiles)
{
    m_searchForFiles = newSearchForFiles;
}
