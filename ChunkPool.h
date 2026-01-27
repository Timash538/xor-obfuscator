#ifndef CHUNKPOOL_H
#define CHUNKPOOL_H
#include <ChunkProcessor.h>
#include <QVector>
#include <qtypes.h>

class ChunkPool
{
public:
    explicit ChunkPool(const qint64 max_chunks) : m_maxChunks(max_chunks),m_freeCapacity(max_chunks) {}

    ChunkProcessor* getChunk();
    ChunkProcessor* freeChunk(int);

private:
    QVector<ChunkProcessor*> m_chunks;
    QVector<bool> m_freeChunks;
    int m_maxChunks;
    int m_freeCapacity;
};

#endif // CHUNKPOOL_H
