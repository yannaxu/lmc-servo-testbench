#ifndef LMC_XML_READER_PROFILE_H
#define LMC_XML_READER_PROFILE_H

#include <QtWidgets>
#include <QXmlStreamReader>
#include "lmc_profile_unit.h"

QT_BEGIN_NAMESPACE
QT_END_NAMESPACE

class LMC_XML_Reader_Profile
{
public:
    LMC_XML_Reader_Profile();
    bool readXPF(QIODevice *device);
    QString errorString() const;
    QList<LMC_Profile_Unit> listProfileUnit;
    QString strXPFProtocol;
private:
    QXmlStreamReader xml;
};

#endif // LMC_XML_READER_PROFILE_H
