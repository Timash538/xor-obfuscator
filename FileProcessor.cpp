#include <FileProcessor.h>
#include <FileTask.h>
#include <QDebug>

void FileProcessor::processFiles(const QVector<QPair<QString, qint64>>& files, const QDir& outputDir, bool modify, QByteArray xorKey, qint64 chunkSize)
{
    m_chunkSize = chunkSize;
    calculateTotalChunks(files);

    QThreadPool* pool = QThreadPool::globalInstance();
    int maxThreads = qMax(1, QThread::idealThreadCount());
    pool->setMaxThreadCount(maxThreads);

    for (auto& file : files)
    {
        FileTask* task = new FileTask(file.first, outputDir,modify, xorKey, m_chunkSize, this);

        connect(task, &FileTask::chunkFinished, this, &FileProcessor::onChunkCompleted);
        connect(task, &FileTask::fileFinished, this, &FileProcessor::onFileFinished);
        pool->start(task);
    }
}

void FileProcessor::calculateTotalChunks(const QVector<QPair<QString, qint64>>& files)
{
    int total = 0;
    for (auto& file : files)
    {
        total += (file.second + m_chunkSize - 1) / m_chunkSize;
    }
    m_totalChunks.storeRelaxed(total);
    qDebug() << "Total chunks: " << total;
}

void FileProcessor::onChunkCompleted()
{
    int completed = m_completeChunks.fetchAndAddRelaxed(1)+1;
    int total = m_totalChunks.loadRelaxed();

    if (completed == total)
    {
        emit finished();
        return;
    }
    int percent = static_cast<int>((static_cast<qreal>(completed) / total) * 100);
    emit progressUpdated(percent);
}

void FileProcessor::onFileFinished(QString filename)
{
    emit fileFinished(filename);
}
