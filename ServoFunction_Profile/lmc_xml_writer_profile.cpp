#include "lmc_xml_writer_profile.h"

LMC_XML_Writer_Profile::LMC_XML_Writer_Profile()
{
}

bool LMC_XML_Writer_Profile::writeXPF(QIODevice *device, const QList<LMC_Profile_Unit> &listProfileUnit)
{
    QXmlStreamWriter xml;
    xml.setAutoFormatting(true);

    xml.setDevice(device);
    xml.writeStartDocument();
    xml.writeDTD("<!DOCTYPE LMC_Profile>");
    xml.writeStartElement("LMC_Profile");
    xml.writeAttribute("protocol", QString("XPF_PROTOCOL_EXTENDED"));

        xml.writeStartElement("ProfileList");
        for(int row =0; row<listProfileUnit.count();row++){
            xml.writeStartElement("Profile");
            xml.writeTextElement(QString("TimeStart"),listProfileUnit[row].strTimeStart);
            xml.writeTextElement(QString("TimeSpan"),listProfileUnit[row].strTimeSpan);
            xml.writeTextElement(QString("Value"),listProfileUnit[row].strValue);
            xml.writeTextElement(QString("Comment"),listProfileUnit[row].strComment);
            xml.writeEndElement();
        }
        xml.writeEndElement();

    xml.writeEndDocument();
    return true;
}

