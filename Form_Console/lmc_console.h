#ifndef LMC_CONSOLE_H
#define LMC_CONSOLE_H

#include <QPlainTextEdit>

class LMC_Console : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit LMC_Console(QWidget *parent = nullptr);
    void putData(const QString str,bool bLineFeed = false);
protected:
    void keyPressEvent(QKeyEvent *e) Q_DECL_OVERRIDE;
    void mousePressEvent(QMouseEvent *e) Q_DECL_OVERRIDE;
    void mouseDoubleClickEvent(QMouseEvent *e) Q_DECL_OVERRIDE;
    void contextMenuEvent(QContextMenuEvent *e) Q_DECL_OVERRIDE;
};

#endif // LMC_CONSOLE_H
