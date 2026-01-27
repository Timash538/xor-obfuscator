#ifndef FILEPROCESSOR_H
#define FILEPROCESSOR_H

#include <QThreadPool>
#include <QByteArray>
#include <QDir>

class FileProcessor : public QObject
{
    Q_OBJECT
public:
    explicit FileProcessor(QObject* _parent = nullptr) : QObject(_parent)
    {}

    void processFiles(
        const QVector<QPair<QString, qint64>>& files,
        const QDir& outputDir,
        bool modify,
        QByteArray xorKey,
        qint64 chunkSize);

signals:
    void progressUpdated(int percent);
    void finished();
    void fileFinished(QString filename);

private:
    void calculateTotalChunks(const QVector<QPair<QString, qint64>>& files);
    void onChunkCompleted();
    void onFileFinished(QString filename);

    QAtomicInteger<int> m_completeChunks;
    QAtomicInteger<int> m_totalChunks;
    qint64 m_chunkSize;
};
#endif // FILEPROCESSOR_H
