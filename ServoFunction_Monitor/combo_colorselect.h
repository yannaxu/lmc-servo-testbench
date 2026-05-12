#ifndef COMBO_COLORSELECT_H
#define COMBO_COLORSELECT_H

#include <QComboBox>
#include <QtWidgets>

QT_BEGIN_NAMESPACE
class QColor;
class QWidget;
QT_END_NAMESPACE

class Combo_ColorSelect : public QComboBox
{
public:
    Combo_ColorSelect();
public:
    QColor color() const;
    void setColorId(uchar ucID);
    static QColor getTraceColorAt(int nIndex);
    static QString getTraceColorNameAt(int nIndex);
private:
    void populateList();
};

#endif // COMBO_COLORSELECT_H
