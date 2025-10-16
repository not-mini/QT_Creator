#include "mytextedit.h"



void MyTextEdit::mousePressEvent(QMouseEvent *e){
    //처음 한번만 초기화
    if(!cleared){
        clear();
        cleared = true;
    }

    QTextEdit::mousePressEvent(e);
}
