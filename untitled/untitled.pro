# .pro는 Qt 프로젝트에서 사용할 c파일 또는 h파일등을 관리하며 Qt에서 제공하는 각종 라이브러리 추가시 사용합니다.
QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mytextedit.cpp \
    widget.cpp

HEADERS += \
    mytextedit.h \
    widget.h

FORMS += \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


#WINDOW_SDK_VERSION 변경 반영 코드

win32 {
    # SDK 버전 강제 지정
    WINDOWS_SDK_VERSION = 10.0.22621.0

    # qmake가 사용할 환경 변수로 전달
    QMAKE_CXXFLAGS += -DWINSDK_FORCE_VERSION=$(WINDOWS_SDK_VERSION)
    QMAKE_CFLAGS   += -DWINSDK_FORCE_VERSION=$(WINDOWS_SDK_VERSION)

    # Windows SDK 경로 직접 명시 (필요 시)
    QMAKE_INCDIR += "C:/Program Files (x86)/Windows Kits/10/Include/$${WINDOWS_SDK_VERSION}/ucrt"
    QMAKE_INCDIR += "C:/Program Files (x86)/Windows Kits/10/Include/$${WINDOWS_SDK_VERSION}/shared"
    QMAKE_INCDIR += "C:/Program Files (x86)/Windows Kits/10/Include/$${WINDOWS_SDK_VERSION}/um"

    QMAKE_LIBDIR += "C:/Program Files (x86)/Windows Kits/10/Lib/$${WINDOWS_SDK_VERSION}/ucrt/x64"
    QMAKE_LIBDIR += "C:/Program Files (x86)/Windows Kits/10/Lib/$${WINDOWS_SDK_VERSION}/um/x64"

    # Visual Studio 2015의 기본 툴체인 경로 (필요 시 수정)
    #QMAKE_CXXFLAGS += -Zc:__cplusplus
}

# -------------------------------
# ✅ 빌드 경로, 문자 인코딩 등
# -------------------------------
CONFIG += c++14
QMAKE_TARGET_COMPILER = MSVC2015

RESOURCES += \
    ../../icon/resource.qrc

#여기까지
