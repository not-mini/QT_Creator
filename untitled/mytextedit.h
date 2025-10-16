#ifndef MYTEXTEDIT_H
#define MYTEXTEDIT_H
#include <QTextEdit>
#include <QMouseEvent>


class MyTextEdit : public QTextEdit
{
    Q_OBJECT
public:
    explicit MyTextEdit(QWidget* parent = nullptr) : QTextEdit(parent){}
protected:
    void mousePressEvent(QMouseEvent *e) override;
private:
    bool cleared = false;
};

#endif // MYTEXTEDIT_H
