#ifndef LMC_COMBOBOXDELEGATE_H
#define LMC_COMBOBOXDELEGATE_H

#include <QStyledItemDelegate>

class LMC_ComboBoxDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    LMC_ComboBoxDelegate(QObject *parent = 0);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;

    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const override;

    void updateEditorGeometry(QWidget *editor,
        const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

#endif // LMC_COMBOBOXDELEGATE_H
