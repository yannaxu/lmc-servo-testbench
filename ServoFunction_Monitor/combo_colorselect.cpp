#include "combo_colorselect.h"

Combo_ColorSelect::Combo_ColorSelect()
{
    populateList();
}

QColor Combo_ColorSelect::color() const
{
    return qvariant_cast<QColor>(itemData(currentIndex(), Qt::DecorationRole));
}

void Combo_ColorSelect::setColorId(uchar ucID)
{
    if(ucID >= count()) ucID = ucID%count();
    setCurrentIndex(ucID);
}

QColor Combo_ColorSelect::getTraceColorAt(int nIndex)
{
    if(nIndex < 0) nIndex = 0;
    if(nIndex > 16) nIndex = 16;
    nIndex += 2;

    return QColor((Qt::GlobalColor)nIndex);
}

QString Combo_ColorSelect::getTraceColorNameAt(int nIndex)
{
    if(nIndex < 0) nIndex = 0;
    if(nIndex > 16) nIndex = 16;
    nIndex += 2;

    if(nIndex == Qt::white) return QString(tr("white"));
    else if(nIndex == Qt::black) return QString(tr("black"));
    else if(nIndex == Qt::red) return QString(tr("red"));
    else if(nIndex == Qt::darkRed) return QString(tr("darkRed"));
    else if(nIndex == Qt::green) return QString(tr("green"));
    else if(nIndex == Qt::darkGreen) return QString(tr("darkGreen"));
    else if(nIndex == Qt::blue) return QString(tr("blue"));
    else if(nIndex == Qt::darkBlue) return QString(tr("darkBlue"));
    else if(nIndex == Qt::cyan) return QString(tr("cyan"));
    else if(nIndex == Qt::darkCyan) return QString(tr("darkCyan"));
    else if(nIndex == Qt::magenta) return QString(tr("magenta"));
    else if(nIndex == Qt::darkMagenta) return QString(tr("darkMagenta"));
    else if(nIndex == Qt::yellow) return QString(tr("yellow"));
    else if(nIndex == Qt::darkYellow) return QString(tr("darkYellow"));
    else if(nIndex == Qt::gray) return QString(tr("gray"));
    else if(nIndex == Qt::darkGray) return QString(tr("darkGray"));
    else if(nIndex == Qt::lightGray) return QString(tr("lightGray"));
    else return QString(tr("Unknown"));
}

void Combo_ColorSelect::populateList()
{
    for (int i = 0; i <= 16; i++) {
        insertItem(i, getTraceColorNameAt(i));
        setItemData(i, getTraceColorAt(i), Qt::DecorationRole);
    }
}
