#include "lmc_xml_reader_profile.h"

LMC_XML_Reader_Profile::LMC_XML_Reader_Profile()
{
}
bool LMC_XML_Reader_Profile::readXPF(QIODevice *device)
{
    listProfileUnit.clear();
    xml.setDevice(device);
    if (xml.readNextStartElement()) {
        if (xml.name() == "LMC_Profile" && xml.attributes().value("protocol") == "XPF_PROTOCOL_EXTENDED"){
            strXPFProtocol=xml.attributes().value("protocol").toString();
            while (xml.readNextStartElement()) {
                if (xml.name() == "ProfileList")
                    while (xml.readNextStartElement()) {
                        if (xml.name() == "Profile"){
                            LMC_Profile_Unit profile_Unit;
                            while (xml.readNextStartElement()) {
                                QString str=xml.name().toString();
                                QString strContent = xml.readElementText();
                                if(str=="TimeStart"){
                                    profile_Unit.strTimeStart = strContent;
                                }
                                else if(str=="TimeSpan"){
                                    profile_Unit.strTimeSpan = strContent;
                                }
                                else if(str=="Value"){
                                    profile_Unit.strValue = strContent;
                                }
                                else if(str=="Comment"){
                                    profile_Unit.strComment = strContent;
                                }
                                else{
                                    xml.skipCurrentElement();
                                }
                             }
                            listProfileUnit.append(profile_Unit);
                        }
                        else{
                            xml.skipCurrentElement();
                        }
                    }
                else
                    xml.skipCurrentElement();
            }
        }
        else
            xml.raiseError(QObject::tr("The file is not an LMC_Profile Format or it's protocol is not supported.\n    Supported Protocols: XPF_PROTOCOL_EXTENDED"));
    }
    return !xml.error();
}
QString LMC_XML_Reader_Profile::errorString() const
{
    return QObject::tr("%1\nLine %2, column %3").arg(xml.errorString()).arg(xml.lineNumber()).arg(xml.columnNumber());
}

