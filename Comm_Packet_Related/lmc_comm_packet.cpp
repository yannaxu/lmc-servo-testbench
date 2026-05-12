#include "lmc_comm_packet.h"

LMC_Comm_Packet::LMC_Comm_Packet(uchar paraID, uchar paraPKT_ID, const QByteArray &paraData)
{
    ucID = paraID;
    ucPKT_ID = paraPKT_ID;
    ucDataLen = paraData.length();
    baData.append(paraData);
    make_XOR();
}

LMC_Comm_Packet::LMC_Comm_Packet(const QByteArray &paraContent)
{
    ucID = paraContent.at(2);
    ucPKT_ID = paraContent.at(3);
    ucDataLen = paraContent.at(4);
    baData.append(paraContent.mid(5,ucDataLen));
    ucXOR = paraContent.at(5+ucDataLen);
}

LMC_Comm_Packet::LMC_Comm_Packet()
{
    LMC_Comm_Packet(0x00,0x00,QByteArray());
}

QByteArray LMC_Comm_Packet::getContent() const
{
    QByteArray baRet;
    baRet.append(SOP1);
    baRet.append(SOP2);
    baRet.append(ucID);
    baRet.append(ucPKT_ID);
    baRet.append(ucDataLen);
    baRet.append(baData);
    baRet.append(ucXOR);
    return baRet;
}

uchar LMC_Comm_Packet::make_XOR()
{
    ucXOR = ucID ^ ucPKT_ID ^ ucDataLen;
    for(uchar ucIndex  = 0;ucIndex<ucDataLen;ucIndex++)  ucXOR ^= baData.at(ucIndex);
    return ucXOR;
}
