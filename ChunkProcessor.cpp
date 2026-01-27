#include <ChunkProcessor.h>
#include <QDebug>

void ChunkProcessor::run()
{
    size_t keySize = xorKey.size();
    for (qint64 i = 0; i < size; i++)
    {
        data_2[i] = data_1[i] ^ xorKey[(offset + i) % keySize];
    }
    emit chunkCompleted();
}
