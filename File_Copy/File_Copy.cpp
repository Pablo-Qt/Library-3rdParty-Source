#include <QDebug>

#include "File_Copy.h"
#include "Private/File_CopyPrivate.h"

File_Copy::File_Copy(QObject *parent)
    : QObject(parent), d_ptr(new File_CopyPrivate(this))
{
}

File_Copy::~File_Copy()
{
}

QString File_Copy::source() const
{
    Q_D(const File_Copy);
    return d->m_source;
}
void File_Copy::setSource(const QString &source)
{
    Q_D(File_Copy);
    d->setSource(source);
}

QString File_Copy::destination() const
{
    Q_D(const File_Copy);
    return d->m_destination;
}
void File_Copy::setDestination(const QString &destination)
{
    Q_D(File_Copy);
    d->setDestination(destination);
}

bool File_Copy::overwrite() const
{
    Q_D(const File_Copy);
    return d->m_overwrite;
}
void File_Copy::setOverwrite(bool overwrite)
{
    Q_D(File_Copy);
    d->setOverwrite(overwrite);
}

qint64 File_Copy::fileSize() const
{
    Q_D(const File_Copy);
    return d->fileSize();
}

bool File_Copy::ready() const
{
    Q_D(const File_Copy);
    return d->ready();
}

void File_Copy::copy()
{
    Q_D(File_Copy);
    d->copy();
}

void File_Copy::cancel()
{
    Q_D(File_Copy);
    d->cancel();
}

