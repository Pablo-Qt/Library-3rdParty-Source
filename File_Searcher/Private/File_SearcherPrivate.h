#ifndef FILE_SEARCHER_PRIVATE_H
#define FILE_SEARCHER_PRIVATE_H

#include <QObject>
#include <QString>
#include <QThread>

class File_Searcher;
class File_Searcher_Worker;
class File_SearcherPrivate : public QObject
{
    Q_OBJECT
public:
    explicit File_SearcherPrivate(File_Searcher* q);
    ~File_SearcherPrivate();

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

    Q_DECLARE_PUBLIC(File_Searcher)
};

#endif // FILE_SEARCHER_PRIVATE_H
