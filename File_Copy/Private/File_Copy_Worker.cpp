#include <QFile>
#include <QFileInfo>
#include <QDir>

#include "File_Copy_Worker.h"

static const qint64 COPY_CHUNK_SIZE = 1024 * 1024 * 4; // 4 MB chunks

File_Copy_Worker::File_Copy_Worker(QObject *parent)
    : QObject(parent), m_cancelRequested(false)
{

}

void File_Copy_Worker::cancel()
{
    m_cancelRequested.store(true);
}

void File_Copy_Worker::copy(const QString &source, const QString &destination, bool overwrite)
{
    m_cancelRequested.store(false);

    QFileInfo srcInfo(source);
    if (!srcInfo.exists() || !srcInfo.isFile()) {
        QString error_msg = QString::fromLatin1("Source not found or not a file: %1").arg(source);
        qDebug() << error_msg;
        emit error(error_msg);
        emit finished(false);
        return;
    }

    if (QFile::exists(destination)) {
        if (!overwrite) {
            QString error_msg = QString::fromLatin1("Destination exists: %1").arg(destination);
            qDebug() << error_msg;
            emit error(error_msg);
            emit finished(false);
            return;
        }
    }

    QFile src(source);
    if (!src.open(QIODevice::ReadOnly)) {
        QString error_msg = QString::fromLatin1("Failed to open source: %1").arg(source);
        qDebug() << error_msg;
        emit error(error_msg);
        emit finished(false);
        return;
    }

    // Use QSaveFile to ensure atomic write on success
    QFile dst(destination);
    if (!dst.open(QIODevice::WriteOnly)) {
        src.close();
        QString error_msg = QString::fromLatin1("Failed to open destination: %1").arg(destination);
        qDebug() << error_msg;
        emit error(error_msg);
        emit finished(false);
        return;
    }

    const qint64 total = srcInfo.size();
    qint64 copied = 0;

    QByteArray buffer;
    buffer.resize(static_cast<int>(COPY_CHUNK_SIZE));

    while (!src.atEnd()) {
        if (m_cancelRequested.load()) {
            // Abort gracefully
            src.close();
            dst.close();
            QString error_msg = QString::fromLatin1("Copy canceled");
            qDebug() << error_msg;
            emit error(error_msg);
            emit finished(false);
            return;
        }

        qint64 nread = src.read(buffer.data(), buffer.size());
        if (nread < 0) {
            src.close();
            dst.close();
            QString error_msg = QString::fromLatin1("Read error at %1 bytes").arg(QString::number(copied));
            qDebug() << error_msg;
            emit error(error_msg);
            emit finished(false);
            return;
        }
        if (nread == 0) {
            break; // EOF
        }

        qint64 nwritten = dst.write(buffer.constData(), nread);
        if (nwritten != nread) {
            src.close();
            dst.close();
            int err = errno;
            qDebug() << "Write failed, errno:" << err << ", message:" << strerror(err);
            qDebug() << "Write failed:" << dst.errorString();
            QString error_msg = QString::fromLatin1("Write error %1 bytes (read %2)").arg(QString::number(nwritten), QString::number(nread));
            qDebug() << error_msg;
            emit error(error_msg);
            emit finished(false);
            return;
        }

        copied += nread;
        emit progress(copied, total);
    }

    src.close();
    dst.close();
    emit finished(true);
}
