QT += core gui widgets network sql multimedia \
      quick printsupport core5compat charts
      QT += core gui network sql printsupport charts

      # Pour les graphiques statistiques
      QT += charts

      # Pour les requêtes réseau
      QT += network


      QT += printsupport serialport
      greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
QT += core gui printsupport
QT += serialport
QT += core serialport network
QT += core gui serialport network




CONFIG += c++17

SOURCES += \
    arduino.cpp \
    boutique.cpp \
    email.cpp \
    evenement.cpp \
    reclamation.cpp \
    smsmanager.cpp \
    connection.cpp \
    locataires.cpp \
    main.cpp \
    mainwindow.cpp \
    employer.cpp \
    login.cpp \
    transaction.cpp



HEADERS += \
    arduino.h \
    boutique.h \
    email.h \
    evenement.h \
    reclamation.h \
    smsmanager.h \
    connection.h \
    locataires.h \
    mainwindow.h \
    employer.h \
    login.h \
    transaction.h



FORMS += \
    login.ui \
    mainwindow.ui
RESOURCES += src.qrc
