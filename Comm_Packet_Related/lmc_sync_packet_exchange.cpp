#include "lmc_sync_packet_exchange.h"
#include "lmc_servo_testbench_defines.h"
#include <synchapi.h>

LMC_SYNC_Packet_Exchange::LMC_SYNC_Packet_Exchange(QObject *parent) : QObject(parent)
{
    ucSyncState = SYNC_NONE;
}

void LMC_SYNC_Packet_Exchange::receivedData(uchar paraPKT_ID, const QByteArray &paraData)
{
    if( paraPKT_ID == ucPKT_ID){
        if(getSyncState() == SYNC_START){
            baData.clear();
            baData.append(paraData);
            ucSyncState = SYNC_END;
        }
    }
}

uchar LMC_SYNC_Packet_Exchange::tryStartTask(uchar paraPKT_ID, int nTimeOut_Capture)
{
    if(mutexSync.tryLock(nTimeOut_Capture)){
        setSyncState(SYNC_START);
        ucPKT_ID = paraPKT_ID;
        return LMC_COMM_ASK_SUCCESS;
    }
    else{
      return LMC_COMM_ASK_FAIL_INVALID;
    }
}

uchar LMC_SYNC_Packet_Exchange::waitForTaskDone(int nTimeOut_Task)
{
    QTime time;
    time.start();
    while(1){
        Sleep(10);
        if(getSyncState() == SYNC_END){
            return SYNC_END;
        }
        else if(time.elapsed() > nTimeOut_Task){
            setSyncState(SYNC_TIMEOUT);
            return SYNC_TIMEOUT;
        }
    }
}

uchar LMC_SYNC_Packet_Exchange::endTask()
{
    setSyncState(SYNC_NONE);
    mutexSync.unlock();
    return 1;
}

uchar LMC_SYNC_Packet_Exchange::setSyncState(uchar paraSync)
{
    ucSyncState = paraSync;
    return 1;
}

uchar LMC_SYNC_Packet_Exchange::getSyncState()
{
    return ucSyncState;
}
