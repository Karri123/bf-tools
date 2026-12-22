#include "codeeditor.hh"
#include "linenumberarea.hh"

#include <QPainter>
#include <QTextBlock>
#include <QShortcut>


using namespace std;

CodeEditor::CodeEditor(QWidget *parent) : QPlainTextEdit(parent)
{
    lineNumberArea = new LineNumberArea(this);

    connect(this, SIGNAL(blockCountChanged(int)), this, SLOT(updateLineNumberAreaWidth(int)));
    connect(this, SIGNAL(updateRequest(QRect,int)), this, SLOT(updateLineNumberArea(QRect,int)));
    connect(this, SIGNAL(cursorPositionChanged()), this, SLOT(highlightCurrentLine()));

    updateLineNumberAreaWidth(0);
    highlightCurrentLine();

    auto* open = new QShortcut(QKeySequence::Open, this);
    connect(
        open,
        &QShortcut::activated,
        this,
        &CodeEditor::file_open
        );

    auto* save = new QShortcut(QKeySequence::Save, this);
    save->setContext(Qt::WidgetShortcut);
    connect(
        save,
        &QShortcut::activated,
        this,
        &CodeEditor::file_save
        );

    connect(
        this,
        &QPlainTextEdit::textChanged,
        this,
        &CodeEditor::on_text_changed
        );
}

void CodeEditor::on_text_changed()
{
    QString text = toPlainText();
    document()->setModified(true);
}

bool CodeEditor::file_save()
{
    if (filepath_.isEmpty())
    {
        filepath_ = QFileDialog::getSaveFileName(
            this,
            "Save Brainfuck program",
            "untitled.b",
            "Brainfuck files (*.b *.bf);;All files (*)"
            );
    }

    QFile file(filepath_);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        return false;
    }

    QString text = toPlainText();
    QTextStream stream(&file);
    stream << text;

    document()->setModified(false);
    emit file_updated(toPlainText());
    return true;
}

bool CodeEditor::load_file(const QString& path)
{
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return false;
    }

    QTextStream stream(&file);
    QString contents = stream.readAll();

    if (stream.status() != QTextStream::Ok)
    {
        return false;
    }

    setPlainText(contents);
    filepath_ = path;

    document()->setModified(false);

    emit file_updated(toPlainText());
    return true;
}

void CodeEditor::file_open()
{
    QString path = QFileDialog::getOpenFileName(
        this,
        "Select Brainfuck program",
        QString(),
        "Brainfuck files (*.bf *.b);;All files (*)"
        );

    if (path.isEmpty())
    {
        return;
    }

    if (!load_file(path))
    {
        QMessageBox::warning(
            this,
            "Error",
            "Could not open the selected file."
            );
    }
}

int CodeEditor::lineNumberAreaWidth()
{
    int digits = 1;
    int max = qMax(1, blockCount());
    while (max >= 10) {
        max /= 10;
        ++digits;
    }

    int space = 3 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;

    return space;
}

void CodeEditor::updateLineNumberAreaWidth(int /* newBlockCount */)
{
    setViewportMargins(lineNumberAreaWidth(), 0, 0, 0);
}

void CodeEditor::updateLineNumberArea(const QRect &rect, int dy)
{
    if (dy)
        lineNumberArea->scroll(0, dy);
    else
        lineNumberArea->update(0, rect.y(), lineNumberArea->width(), rect.height());

    if (rect.contains(viewport()->rect()))
        updateLineNumberAreaWidth(0);
}

void CodeEditor::resizeEvent(QResizeEvent *e)
{
    QPlainTextEdit::resizeEvent(e);

    QRect cr = contentsRect();
    lineNumberArea->setGeometry(QRect(cr.left(), cr.top(), lineNumberAreaWidth(), cr.height()));
}


void CodeEditor::highlightCurrentLine()
{
    QList<QTextEdit::ExtraSelection> extraSelections;

    if (!isReadOnly()) {
        QTextEdit::ExtraSelection selection;

        QColor lineColor = QColor(Qt::yellow).lighter(160);

        selection.format.setBackground(lineColor);
        selection.format.setProperty(QTextFormat::FullWidthSelection, true);
        selection.cursor = textCursor();
        selection.cursor.clearSelection();
        extraSelections.append(selection);
    }

    setExtraSelections(extraSelections);

    if (highlighted_instruction_.has_value())
    {
        QTextEdit::ExtraSelection selection;
        QTextCursor cursor(document());

        cursor.setPosition(highlighted_instruction_.value());
        cursor.movePosition(
            QTextCursor::Right,
            QTextCursor::KeepAnchor
            );

        selection.cursor = cursor;
        selection.format.setBackground(QColor("#22c55e"));
        selection.format.setForeground(Qt::black);

        extraSelections.append(selection);
    }

    setExtraSelections(extraSelections);
}


void CodeEditor::lineNumberAreaPaintEvent(QPaintEvent *event)
{
    QPainter painter(lineNumberArea);
    painter.fillRect(event->rect(), Qt::lightGray);
    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = (int) blockBoundingGeometry(block).translated(contentOffset()).top();
    int bottom = top + (int) blockBoundingRect(block).height();


    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString number = QString::number(blockNumber + 1);
            painter.setPen(Qt::black);
            painter.drawText(0, top, lineNumberArea->width(), fontMetrics().height(),
                             Qt::AlignRight, number);
        }

        block = block.next();
        top = bottom;
        bottom = top + (int) blockBoundingRect(block).height();
        ++blockNumber;
    }
}

void CodeEditor::highlight_instruction(optional<size_t> idx)
{
    highlighted_instruction_ = idx;
    highlightCurrentLine();
}



