#include "lmc_comboboxdelegate.h"
#include <QComboBox>
#include "lmc_parameter.h"

LMC_ComboBoxDelegate::LMC_ComboBoxDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *LMC_ComboBoxDelegate::createEditor(QWidget *parent,
    const QStyleOptionViewItem &/* option */,
    const QModelIndex &index) const
{
    QComboBox *editor = new QComboBox(parent);
    editor->addItems(LMC_Parameter::getFieldContents((PARAMETER_FIELD)index.column()));
    return editor;
}

void LMC_ComboBoxDelegate::setEditorData(QWidget *editor,const QModelIndex &index) const
{
    QString value = index.model()->data(index, Qt::DisplayRole).toString();
    QComboBox *comboBox = static_cast<QComboBox*>(editor);
    comboBox->setCurrentText(value);
}

void LMC_ComboBoxDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                   const QModelIndex &index) const
{
    QComboBox *comboBox = static_cast<QComboBox*>(editor);
    //comboBox->interpretText();
    int value = comboBox->currentIndex();
    model->setData(index, value, Qt::EditRole);
}

void LMC_ComboBoxDelegate::updateEditorGeometry(QWidget *editor,
    const QStyleOptionViewItem &option, const QModelIndex &/* index */) const
{
    editor->setGeometry(option.rect);
}
