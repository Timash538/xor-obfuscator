#include <FileTask.h>
#include "ChunkProcessor.h"

void FileTask::run()
{
    processFile();
}

void FileTask::processFile()
{
    QFile inFile(m_inputFile);
    if (QFile(m_inputFile).size() == 0)
    {
        emit fileFinished(m_inputFile);
        return;
    }
    QString outputFile = createOutputFile(m_inputFile,m_outputDir,m_modify);
    QFile outFile(outputFile);

    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        throw std::runtime_error(QString("Failed to open input: %1").arg(inFile.errorString()).toStdString());
    }

    if (!outFile.open(QIODevice::ReadWrite | QIODevice::Truncate | QIODevice::Unbuffered)) {
        inFile.close();
        throw std::runtime_error(QString("Failed to open output: %1").arg(outFile.errorString()).toStdString());
    }

    qint64 fileSize = inFile.size();
    if (!outFile.resize(fileSize)) {
        inFile.close();
        outFile.close();
        throw std::runtime_error("Failed to resize output file");
    }

    uchar* inputData = inFile.map(0, fileSize);
    uchar* outputData = outFile.map(0, fileSize);

    if (!inputData || !outputData) {
        inFile.close();
        outFile.close();
        throw std::runtime_error("Memory mapping failed");
    }

    QThreadPool pool;
    qint64 offset = 0;

    while (offset < fileSize)
    {
        qint64 currentChunkSize = qMin(m_chunkSize, fileSize - offset);
        ChunkProcessor* chunk = new ChunkProcessor(
            inputData + offset,
            outputData + offset,
            m_xorKey,
            currentChunkSize,
            offset);

        connect(chunk, &ChunkProcessor::chunkCompleted, [this]() {
            emit chunkFinished();
        });

        pool.start(chunk);
        offset+=currentChunkSize;
    }

    pool.waitForDone();

    inFile.unmap(inputData);
    outFile.unmap(outputData);
    outFile.flush();
    inFile.close();
    outFile.close();
    emit fileFinished(m_inputFile);
}

QString createOutputFile(QString inputFile, QDir outputDir, bool modify)
{
    QFileInfo inputFileInfo(inputFile);
    QString fileName = inputFileInfo.fileName();

    QString baseOutputPath = outputDir.filePath(fileName);
    QString finalOutputPath = baseOutputPath;

    if (QFile::exists(baseOutputPath))
    {
        if (modify)
        {
            QString baseName = inputFileInfo.baseName();
            QString suffix = inputFileInfo.suffix();
            int counter = 1;

            do {
                finalOutputPath = outputDir.filePath(
                    QString("%1_%2.%3").arg(baseName).arg(counter).arg(suffix));
                counter++;
            } while (QFile::exists(finalOutputPath));
        }
        else
        {
            QFile::remove(baseOutputPath);
            finalOutputPath = baseOutputPath;
        }
    }
    return finalOutputPath;
}
