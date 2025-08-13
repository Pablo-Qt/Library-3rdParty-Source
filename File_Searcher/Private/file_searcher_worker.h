#ifndef FILE_SEARCHER_WORKER_H
#define FILE_SEARCHER_WORKER_H

#include <QObject>

class File_Searcher_Worker : public QObject
{
	Q_OBJECT
public:
	explicit File_Searcher_Worker(QObject *parent = nullptr);

public slots:
    void doSearch(const QString &path, const QString &pattern, const bool searchForFiles = false);

signals:
		void fileFound(const QString &filePath);
		void searchFinished();

};

#endif // FILE_SEARCHER_WORKER_H
