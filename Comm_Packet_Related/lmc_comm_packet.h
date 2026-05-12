#ifndef LMC_COMM_PACKET_H
#define LMC_COMM_PACKET_H

#include <QMetaType>

#include <qglobal.h>
#include <QByteArray>

#define SOP1 0x55
#define SOP2 0xAA

enum COMM_RX_STATE {
    COMM_RX_STATE_IDLE,
    COMM_RX_STATE_SOP1_OK,
    COMM_RX_STATE_SOP2_OK,
    COMM_RX_STATE_ID_OK,
    COMM_RX_STATE_PID_OK,
    COMM_RX_STATE_LENGTH_OK,
    COMM_RX_STATE_DATA_OK,
    COMM_RX_STATE_CheckSum_OK,
    COMM_RX_STATE_Reserved
};

class LMC_Comm_Packet
{
public:
    LMC_Comm_Packet(uchar paraID,uchar paraPKT_ID, const QByteArray& paraData);
    LMC_Comm_Packet(const QByteArray& paraContent);
    LMC_Comm_Packet();

    void clearAll(){ucID = 0x00;ucPKT_ID = 0x00;ucDataLen = 0x00;baData.clear();}
    void appendData(char cData){baData.append(cData);}
    unsigned char getLength(){return ucDataLen;}
    int getDataLength(){return baData.length();}
    void setLength(uchar paraLength){ucDataLen = paraLength;}

    QByteArray getContent() const;
    uchar make_XOR();
    uchar ucID;
    uchar ucPKT_ID;
    uchar ucDataLen;
    QByteArray baData;

private:
    uchar ucXOR;
};

Q_DECLARE_METATYPE(LMC_Comm_Packet)

#endif // LMC_COMM_PACKET_H


