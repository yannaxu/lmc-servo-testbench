#include "lmc_xml_writer_parameter.h"

LMC_XML_Writer_Parameter::LMC_XML_Writer_Parameter()
{
}

bool LMC_XML_Writer_Parameter::writeFile(QIODevice *device, const QList<LMC_Parameter *> &listParameter){
    QXmlStreamWriter xml;
    xml.setAutoFormatting(true);
    xml.setDevice(device);
    xml.writeStartDocument();
    xml.writeDTD("<!DOCTYPE LMC_PARAMETER_BASE>");
    xml.writeStartElement("LMC_PARAMETER_BASE");
    xml.writeAttribute("protocol", "PROTOCOL_XPB");
    //
    foreach (LMC_Parameter* parameter, listParameter) {
        xml.writeStartElement("Parameter");
        for (int i = 0; i < LMC_Parameter::getFieldCount(); i++){
            xml.writeTextElement(LMC_Parameter::getFieldName((PARAMETER_FIELD)i),parameter->getFieldData((PARAMETER_FIELD)i).toString());
        }
        xml.writeEndElement();
    }
    //
    xml.writeEndDocument();
    return true;
}
