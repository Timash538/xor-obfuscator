#ifndef FILETASK_H
#define FILETASK_H
#include <QRunnable>
#include <QObject>
#include <QThreadPool>
#include <QString>

#include <QDir>



QString createOutputFile(QString inputFile, QDir outputDir, bool modify);

class FileTask : public QObject, public QRunnable
{
    Q_OBJECT
public:
    FileTask(const QString& inputFile,
             const QDir& outputDir,
             bool modify,
             const QByteArray& xorKey,
             qint64 chunkSize = 64*1024*1024,
             QObject* parent = nullptr)
        : QObject(parent), m_inputFile(inputFile), m_outputDir(outputDir),
        m_modify(modify), m_xorKey(xorKey), m_chunkSize(chunkSize)
    {
        setAutoDelete(true);
    }

    void run() override;

signals:
    void chunkFinished();
    void fileFinished(QString filename);

private:
    void processFile();

    QString m_inputFile;
    QDir m_outputDir;
    bool m_modify;
    QByteArray m_xorKey;
    qint64 m_chunkSize;
};

#endif // FILETASK_H
