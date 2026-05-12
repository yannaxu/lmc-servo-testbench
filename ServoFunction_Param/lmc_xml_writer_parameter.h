#ifndef LMC_XML_WRITER_PARAMETER_H
#define LMC_XML_WRITER_PARAMETER_H

#include <QXmlStreamWriter>
#include <QList>
#include "lmc_parameter.h"

class LMC_XML_Writer_Parameter
{
public:
    LMC_XML_Writer_Parameter();
    bool writeFile(QIODevice *device,const QList<LMC_Parameter *> &listParameter);
private:
};

#endif // LMC_XML_WRITER_PARAMETER_H
