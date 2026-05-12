#include "lmc_console.h"

#include <QScrollBar>

#include <QtCore/QDebug>

LMC_Console::LMC_Console(QWidget *parent): QPlainTextEdit(parent)
{
    document()->setMaximumBlockCount(100);
    QPalette p = palette();
    p.setColor(QPalette::Base, Qt::black);
    p.setColor(QPalette::Text, Qt::green);
    setPalette(p);
    QFont fontTemp = font();
    fontTemp.setPixelSize(15);
    setFont(fontTemp);
}

void LMC_Console::putData(const QString str, bool bLineFeed)
{
    QTextCursor textCursor;
    textCursor.movePosition(QTextCursor::End);
    setTextCursor(textCursor);
    appendPlainText(str);
    if(bLineFeed) appendPlainText("\n");
    QScrollBar *bar = verticalScrollBar();
    bar->setValue(bar->maximum());
}
void LMC_Console::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Qt::Key_Backspace:
        QPlainTextEdit::keyPressEvent(e);
        break;
    case Qt::Key_Left:
        QPlainTextEdit::keyPressEvent(e);
        break;
    case Qt::Key_Right:
        QPlainTextEdit::keyPressEvent(e);
        break;
    case Qt::Key_Up:
        QPlainTextEdit::keyPressEvent(e);
        break;
    case Qt::Key_Down:
        QPlainTextEdit::keyPressEvent(e);
        break;
    case Qt::Key_Home:
        QPlainTextEdit::keyPressEvent(e);
        break;
    case Qt::Key_End:
        QPlainTextEdit::keyPressEvent(e);
        break;
    case Qt::Key_Delete:
        clear();
        break;
    default:
        //QPlainTextEdit::keyPressEvent(e);
        break;
    }
}

void LMC_Console::mousePressEvent(QMouseEvent *e)
{
    Q_UNUSED(e)
    setFocus();
}

void LMC_Console::mouseDoubleClickEvent(QMouseEvent *e)
{
    Q_UNUSED(e)
}

void LMC_Console::contextMenuEvent(QContextMenuEvent *e)
{
    Q_UNUSED(e)
}
