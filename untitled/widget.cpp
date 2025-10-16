#include "widget.h"
#include "ui_widget.h"




Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    //comboBox 초기화
    ui->comboBox->addItem(QIcon(":/rec/morning_icon.png"),"아침"); //이미지 포함
    ui->comboBox->addItem("점심");
    ui->comboBox->addItem("저녁");

    //slot - signal 연결
    connect(ui->helloWorldButton, SIGNAL(clicked()), this, SLOT(slot_clicked())); //connect()함수를 이용해 slot함수와 slot_clicked(Signal)를 연결

    //slider - spinbox 값 연동 (람다 자체가 슬롯 역할 → receiver를 생략 가능)
    connect(ui->depthSlider, &QSlider::valueChanged, [&](int val){  //valueChanged의 매개변수 : int
        ui->doubleSpinBox->setValue(val / 10.0);
    });
    connect(ui->doubleSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [&](double val){   //valueChanged의 매개변수 : double
        ui->depthSlider->setValue(val * 10);
    });

    std::fstream file(filePath, std::ios::in | std::ios::out |std::ios::trunc);
    //ui->comboInputEdit->installEventFilter(this);
}

Widget::~Widget()
{
    delete ui;

}

void Widget::slot_clicked()
{
    logToFile(Info,"Hello world");	//qt함수 출력문
}


void Widget::on_horizontalSlider_valueChanged(int value)
{

}

void Widget::on_comboButton_clicked()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("comboBoxText");
    msgBox.setText(ui->comboBox->currentText());

    // 전체 윈도우 최소 크기 설정
    msgBox.setMinimumSize(420, 220);

    // 내부 텍스트 QLabel 찾아서 최소 크기와 줄바꿈 허용
    QLabel *label = msgBox.findChild<QLabel*>("qt_msgbox_label");
    if (label) {
        label->setWordWrap(true);
        label->setMinimumSize(260, 160);
    }

    msgBox.exec();
    //QMessageBox::information(this,"comboBoxText",ui->comboBox->currentText()); //(,타이틀명,노출텍스트) 크기조정 불가
}

void Widget::on_comboBox_currentIndexChanged(const QString &arg1)
{
    ui->label->setText(arg1+" 시간 입니다.");

}

void Widget::on_inputButton_clicked()
{
    QString text = ui->comboInputEdit->toPlainText();
    if(text.size()>3){
        QMessageBox::information(this,"comboBoxText","문자열 길이가 깁니다."); //(,타이틀명,노출텍스트) 크기조정 불가
        return;
    }
    //textEdit에 입력한 텍스트 가져오기 toPlainText
    ui->comboBox->insertItem(0,text);
}

//void Widget::on_comboInputEdit_cursorPositionChanged()
//{
//    ui->comboInputEdit->setText("");
//}

void Widget::on_filePathButton_clicked()
{
      //폴더 경로 열기
//    QString dir = QFileDialog::getExistingDirectory(this,
//                                   "파일 선택",
//                                    QDir::currentPath(),
//                                    QFileDialog::ShowDirsOnly);

      filePath = QFileDialog::getOpenFileName(this,
                                                      "파일 선택",                                    //대화상자 제목
                                                      QDir::currentPath(),                          //시작 경로
                                                      "텍스트 파일 (*.txt);;",                       //파일 필터
                                                      nullptr,                                     // 선택된 필터 반환용 (필요 없으면 nullptr)
                                                      QFileDialog::DontUseNativeDialog              //옵션
                                                      ).toStdString();

      ui->filePathLabel->setText(QString::fromStdString(filePath));
      //파일명만 받아오기
//      QFileInfo info(filePath);
//      QString fileName = info.fileName();


      file = std::fstream(filePath, std::ios::in);

      if(file.is_open()){
          std::string line;
          ui->fileEdit->clear();
          while (std::getline(file, line)) {
              ui->fileEdit->appendPlainText(QString::fromStdString(line)); //string to QString 형변환
          }
          file.close();
      }
}

void Widget::on_fileOutputButton_clicked()
{
    file = std::fstream(filePath, std::ios::out | std::ios::trunc);

    if(file.is_open()){
        QString text = ui->fileEdit->toPlainText();
        logToFile(Info, "텍스트 길이:" + toQString(text.length()));
        qDebug() << "내용:" << text;

        file << text.toStdString();
        file.close(); //파일 닫으면서, 디스크에 기록
    }

}

void Widget::resizeEvent(QResizeEvent *)
{
    logToFile(Info, "widjet resize 이벤트 발생");
    QFont font;
    font.setPointSizeF(this->width()*this->height()/100000); // /40은 창크기에 따른 비례 값으로 디버깅하면서 변경해야한다.

    logToFile(Info,"setPointSizeF : " + toQString(this->width()*this->height()/100000));

    if(font.pointSizeF()<=10) //최소폰트 설정
    {
        font.setPointSizeF(10);
    }

    ui->label->setFont(font); //설정된 폰트를 위젯에 적용

}



// -----------------------------------------------------
// logToFile()
//   : 콘솔(qDebug)과 파일(log.txt)에 동시에 로그를 남기는 함수
// -----------------------------------------------------
void Widget::logToFile(LogLevel level, const QString &message)
{
    // log.txt 파일을 한 번만 열기 위해 static 변수 사용
    static QFile logFile("log.txt");
    static bool initialized = false;

    // 처음 실행될 때만 파일 오픈
    if (!initialized) {
        // Append 모드: 기존 로그에 이어서 쓰기
        // Text 모드: \n 자동 변환
        logFile.open(QIODevice::Append | QIODevice::Text);
        initialized = true;
    }

    // 현재 시각 문자열 생성 (예: 2025-10-16 17:45:12)
    QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    // 로그 레벨을 문자열로 변환
    QString levelText;
    switch (level) {
    case Info:    levelText = "INFO"; break;
    case Warning: levelText = "WARN"; break;
    case Error:   levelText = "ERROR"; break;
    case Debug:   levelText = "DEBUG"; break;
    }

    // 로그 1줄 포맷 구성
    // 예: [2025-10-16 17:45:12] [INFO] 프로그램 시작
    QString line = QString("[%1] [%2] %3\n")
                       .arg(time)
                       .arg(levelText)
                       .arg(message);

    // ① 콘솔 출력 (Qt Creator의 Application Output 창에서 확인 가능)
    qDebug().noquote() << line.trimmed();

    // ② 파일 출력 (log.txt에 저장)
    QTextStream out(&logFile);
    out << line;
    out.flush(); // 버퍼에 남지 않게 즉시 기록
}


void Widget::on_depthSlider_valueChanged(int value)
{
    ui->depthLable->setText( QString::number(value)   );
    logToFile(Info,QString::number(value));
    ui->depthLable->adjustSize();
}


template<typename T>
QString Widget::toQString(T input){
    using CleanT = typename std::decay<T>::type; // const, reference 제거


    if (typeid(CleanT) == typeid(int))
        return QString::number(static_cast<int>(input));
    else if (typeid(CleanT) == typeid(double))
        return QString::number(static_cast<double>(input));
//    else if (typeid(CleanT) == typeid(std::string))
//        return QString::fromStdString(static_cast<std::string>(input));
    else
        return QString("Unsupported type");
}


//int a = fromQString<int>(s1);
template<typename T>
T Widget::fromQString(const QString& input) {
    using CleanT = typename std::decay<T>::type; // const, reference 제거

    if (typeid(CleanT) == typeid(int))
        return input.toInt();
    else if (typeid(CleanT) == typeid(double))
        return input.toDouble();
    else if (typeid(CleanT) == typeid(std::string))
        return input.toStdString();
    else {
        // 지원하지 않는 타입인 경우 — 기본값 반환
        return T{};
    }
}
