
#include "File_Searcher.h"
#include "Private/File_SearcherPrivate.h"

File_Searcher::File_Searcher(QObject *parent)
    : QObject(parent)
    , d_ptr(new File_SearcherPrivate(this))
{

}

File_Searcher::~File_Searcher()
{
}

void File_Searcher::startSearch(const QString &path, const QString &pattern)
{
    Q_D(File_Searcher);
    d->startSearch(path, pattern);
}

void File_Searcher::stopSearch()
{
    Q_D(File_Searcher);
    d->stopSearch();
}

bool File_Searcher::searchForFiles() const
{
    Q_D(const File_Searcher);
    return d->searchForFiles();
}

void File_Searcher::setSearchForFiles(bool newSearchForFiles)
{
    Q_D(File_Searcher);
    d->setSearchForFiles(newSearchForFiles);
}
