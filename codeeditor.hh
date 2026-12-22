// https://web.mit.edu/afs/athena/software/texmaker_v5.0.2/qt57/doc/qtwidgets/qtwidgets-widgets-codeeditor-example.html

/*
* Basically the example from there with some modifications
*/

#ifndef CODEEDITOR_HH
#define CODEEDITOR_HH

#include <QPlainTextEdit>
#include <QFileDialog>
#include <QMessageBox>
#include <optional>

using namespace std;


class CodeEditor : public QPlainTextEdit
{
    Q_OBJECT

public:
    CodeEditor(QWidget *parent = 0);

    void lineNumberAreaPaintEvent(QPaintEvent *event);
    int lineNumberAreaWidth();
    void highlight_instruction(optional<size_t> idx);

protected:
    void resizeEvent(QResizeEvent *event) Q_DECL_OVERRIDE;

private slots:
    void on_text_changed();
    bool file_save();
    void file_open();
    bool load_file(const QString& path);
    void updateLineNumberAreaWidth(int newBlockCount);
    void highlightCurrentLine();
    void updateLineNumberArea(const QRect &, int);

signals:
    void file_updated(const QString program);

private:
    QWidget *lineNumberArea;
    QString filepath_ = "";
    optional<size_t> highlighted_instruction_;
};


#endif // CODEEDITOR_HH
