#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QDebug> //qt에서 제공하는 디버그
#include <QMessageBox> //메세지 박스
#include <QFileDialog> //파일 경로 선택
#include <fstream> //텍스트 파일 입출력
#include <string>
#include <QFile>
#include <QTextStream>
#include <QDateTime>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

enum LogLevel {
    Info,
    Warning,
    Error,
    Debug
};



class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    Ui::Widget *ui;
    std::string filePath;
    std::fstream file;

    template<typename T>
    QString toQString(T input);

    template<typename T>
    T fromQString(const QString &input);
private slots:
    void slot_clicked();
    void on_horizontalSlider_valueChanged(int value);
    void on_comboButton_clicked();
    void on_comboBox_currentIndexChanged(const QString &arg1);
    void on_inputButton_clicked();
    //void on_comboInputEdit_cursorPositionChanged();
    void on_filePathButton_clicked();
    void on_fileOutputButton_clicked();
    void resizeEvent(QResizeEvent*);
    void logToFile(LogLevel level, const QString &message);
    void on_depthSlider_valueChanged(int value);
};
#endif // WIDGET_H
