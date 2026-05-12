#ifndef LMC_SYNC_PACKET_EXCHANGE_H
#define LMC_SYNC_PACKET_EXCHANGE_H

#include <QObject>
#include <QMutex>
#include <QTime>

#define SYNC_NONE  0x00
#define SYNC_START  0x01
#define SYNC_END  0x02
#define SYNC_TIMEOUT  0x03

class LMC_SYNC_Packet_Exchange : public QObject
{
    Q_OBJECT
public:
    explicit LMC_SYNC_Packet_Exchange(QObject *parent = nullptr);
public:
    void receivedData(uchar paraPKT_ID,const QByteArray& paraData);
    uchar tryStartTask(uchar paraPKT_ID,int nTimeOut_Capture = 100);
    uchar waitForTaskDone(int nTimeOut_Task = 1000);
    uchar endTask();
    uchar setSyncState(uchar paraSync);
    uchar getSyncState();
    uchar ucPKT_ID;
    QByteArray baData;
private:
    uchar ucSyncState;
    QMutex mutexSync;
public slots:
};

#endif // LMC_SYNC_PACKET_EXCHANGE_H
