
#include "file_searcher.h"
#include "private/file_searcher_private.h"

File_Searcher::File_Searcher(QObject *parent)
: QObject(parent), d(new File_Searcher_Private(this))
{}

File_Searcher::~File_Searcher()
{
	delete d;
}

void File_Searcher::startSearch(const QString &path, const QString &pattern)
{
	d->startSearch(path, pattern);
}

void File_Searcher::stopSearch()
{
	d->stopSearch();
}

bool File_Searcher::searchForFiles() const
{
    return d->searchForFiles();
}

void File_Searcher::setSearchForFiles(bool newSearchForFiles)
{
    d->setSearchForFiles(newSearchForFiles);
}
