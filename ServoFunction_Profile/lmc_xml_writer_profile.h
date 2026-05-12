#ifndef LMC_XML_WRITER_PROFILE_H
#define LMC_XML_WRITER_PROFILE_H

#include <QtWidgets>
#include <QXmlStreamWriter>

#include "lmc_profile_unit.h"

QT_BEGIN_NAMESPACE
class QString;
class QTableWidgetItem;
QT_END_NAMESPACE

class LMC_XML_Writer_Profile
{
public:
    LMC_XML_Writer_Profile();
    bool writeXPF(QIODevice *device,const QList<LMC_Profile_Unit>& listProfileUnit);
};

#endif // LMC_XML_WRITER_PROFILE_H
