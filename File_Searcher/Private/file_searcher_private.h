#ifndef FILE_SEARCHER_PRIVATE_H
#define FILE_SEARCHER_PRIVATE_H

#include <QObject>
#include <QString>
#include <QThread>

class File_Searcher;
class File_Searcher_Worker;
class File_Searcher_Private : public QObject
{
	Q_OBJECT
public:
	explicit File_Searcher_Private(File_Searcher* q);
	~File_Searcher_Private();

	void startSearch(const QString &path, const QString &pattern);
	void stopSearch();

    bool searchForFiles() const;
    void setSearchForFiles(bool newSearchForFiles);

signals:

private slots:
	void do_job();
	void cleanup();

private:
	File_Searcher*				q_ptr;
	QThread*              m_thread = nullptr;
	File_Searcher_Worker*	m_worker = nullptr;

	QString               m_path;
	QString               m_pattern;
    bool                  m_searchForFiles;
};

#endif // FILE_SEARCHER_PRIVATE_H
