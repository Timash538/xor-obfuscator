#ifndef CHUNKPROCESSOR_H
#define CHUNKPROCESSOR_H
#include "qtypes.h"
#include <QRunnable>
#include <QObject>
#include <QByteArray>

class ChunkProcessor : public QObject, public QRunnable
{
    Q_OBJECT
public:
    ChunkProcessor(uchar* _data_1, uchar* _data_2,
                   const QByteArray& _xorKey,
                   qint64 _size, qint64 _offset, QObject* parent = nullptr) :
        QObject(parent), data_1(_data_1), data_2(_data_2), xorKey(_xorKey), size(_size), offset(_offset)
    {setAutoDelete(true);}

    void run() override;

signals:
    void chunkCompleted();

private:
    uchar* data_1;
    uchar* data_2;
    QByteArray xorKey;
    qint64 size;
    qint64 offset;
};
#endif // CHUNKPROCESSOR_H
