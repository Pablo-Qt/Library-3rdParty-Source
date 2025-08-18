#include <QDebug>
#include <QDirIterator>
#include <QThread>
#include <QFileInfo>

#include "File_Searcher_Worker.h"

File_Searcher_Worker::File_Searcher_Worker(QObject *parent)
    : QObject{parent}
{

}

void File_Searcher_Worker::doSearch(const QString& path, const QString& pattern, const bool searchForFiles)
{
    qDebug() << "Start seraching at " << path << " for patten " << pattern;
    QFileInfo checkDir(path);
    if (!checkDir.exists() || !checkDir.isDir()) {
        qWarning() << "Invalid path:" << path;
        emit searchFinished();
        return;
    }

    QStringList nameFilters = pattern.split(';', Qt::SkipEmptyParts);
    if (nameFilters.isEmpty()) {
        nameFilters << "*";
    }

    QDir::Filters filterType = QDir::Dirs | QDir::NoDotAndDotDot;
    if(searchForFiles)
        filterType |= QDir::Files;
    QDirIterator it(path, nameFilters, filterType, QDirIterator::Subdirectories);

    while (it.hasNext()) {
        if (QThread::currentThread()->isInterruptionRequested())
            break;

        QString filePath = it.next();
        emit fileFound(filePath);
    }

    emit searchFinished();
}
