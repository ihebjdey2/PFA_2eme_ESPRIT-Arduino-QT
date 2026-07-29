#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "locataires.h"
#include "transaction.h"
#include "reclamation.h"
#include "connection.h"
#include "smsmanager.h"
#include "employer.h"
#include "login.h"
#include "evenement.h"
#include"boutique.h"
#include "email.h"
#include <QWidget>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QIcon>
#include <QApplication>
#include <QBrush>
#include <QImage>
#include <QSqlError>
#include <QString>
#include <QSqlQuery>
#include <QVariant>
#include <QMessageBox>
#include <QDebug>
#include <QTimer>
#include <QDate>
#include <QRegExp>
#include <QSqlRecord>
#include <QSqlField>
#include <QRegularExpression>
#include <QDateEdit>
#include <QInputDialog>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QPrinter>
#include <QTextDocument>
#include <QFile>
#include <QTextStream>
#include <QTableWidgetItem>
#include <QProgressBar>
#include <QToolButton>
#include <QMenu>
#include <QTextEdit>
#include <QCheckBox>
#include <QDateTimeEdit>
#include <QVBoxLayout>
#include <QPdfWriter>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QSequentialAnimationGroup>
#include <QParallelAnimationGroup>
          // Ta classe perso pour gérer l’envoi de SMS
#include <QStandardPaths>
#include <QSettings>              // Pour lire le fichier config.ini
#include <QString>                // Pour les chaînes de caractères Qt
#include <QDebug>
#include <QProcess>
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QStandardPaths>
#include <QMessageBox>
#include <QDesktopServices> // Ajout de l'en-tête manquant
#include <QUrl>
#include <QDoubleSpinBox>
#include <QDateEdit>
#include <QFormLayout>





MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    populateTransactionComboBoxtriki(); // Remplissage de la combo box avec les transactions existantes


    setupValidatorsmoemen();


    // Ajoutez cette partie pour initialiser Twilio
    smsManager = new SMSManager(this);
    QString configPath = QCoreApplication::applicationDirPath() + "/config.ini";
    QSettings settings(configPath, QSettings::IniFormat);

    qDebug() << "Chemin absolu du fichier config.ini:" << configPath;
    qDebug() << "Fichier existe ?" << QFile::exists(configPath);
    qDebug() << "Chemin absolu du fichier config.ini:" << QFileInfo("config.ini").absoluteFilePath();
    qDebug() << "Fichier existe ?" << QFile::exists("config.ini");

    // Ajoute ici pour vérifier la lecture du fichier config.ini
    qDebug() << "SID:" << settings.value("SID").toString();
    qDebug() << "AUTH_TOKEN:" << settings.value("AUTH_TOKEN").toString();
    qDebug() << "TWILIO_NUMBER:" << settings.value("TWILIO_NUMBER").toString();



    // Configuration Twilio (à mettre dans un fichier config.ini en production)
    // ...existing code...
    smsManager->configure(
        settings.value("SID").toString(),
        settings.value("AUTH_TOKEN").toString(),
        settings.value("TWILIO_NUMBER").toString()
        );
    // ...existing code...
    // Connexion du signal de retour
    connect(smsManager, &SMSManager::smsSent, this, [this](bool success, const QString& message) {
        showNotification(message, success ? "success" : "error");
    });
    Connection db;
    if (!db.createconnect()) {
        showNotification("Échec de la connexion à la base de données!");
        return;
    }

    popupNotificationContainer = ui->popupNotificationContainer;
    setWindowTitle("BUY WAY");
    setWindowIcon(QIcon(":/Img/src/img/BUY_WAY_LOGO.png"));
    setMouseTracking(true);
    leftMenu = ui->leftMenuContainer;
    centerMenuContainer = ui->centerMenuContainer;

    ui->stackedWidget_3->setCurrentIndex(1);
    leftMenu->setMaximumWidth(53);
    popupNotificationContainer->hide();

    ui->date->setText(QDate::currentDate().toString("yyyy-MM-dd"));
    ui->date_fin->setText(QDate::currentDate().addMonths(1).toString("yyyy-MM-dd"));

    connect(ui->menuBtn, &QPushButton::clicked, this, &MainWindow::toggleMenu);
    connect(ui->closeBtn, &QPushButton::clicked, this, &MainWindow::closeWindow);
    connect(ui->minimizeBtn, &QPushButton::clicked, this, &MainWindow::minimizeWindow);
    connect(ui->restoreBtn, &QPushButton::clicked, this, &MainWindow::restoreWindow);
    connect(ui->settingBtn, &QPushButton::clicked, this, &MainWindow::onSettingsClicked);
    connect(ui->informationBtn, &QPushButton::clicked, this, &MainWindow::showInformationPage);
    connect(ui->helpBtn, &QPushButton::clicked, this, &MainWindow::showHelpPage);
    connect(ui->closeCenterMenuBtn, &QPushButton::clicked, this, &MainWindow::onCloseCenterMenuClicked);
    /* home data widget */
    connect(ui->homeBtn, &QPushButton::clicked, this, &MainWindow::onHomeBtnClicked);
    connect(ui->dataBtn, &QPushButton::clicked, this, &MainWindow::onDataBtnClicked);

    connect(ui->boutiqueData, &QPushButton::clicked, this, &MainWindow::onBoutiqueDataBtnClicked);
    connect(ui->employerData, &QPushButton::clicked, this, &MainWindow::onEmployerDataBtnClicked);
    connect(ui->evenementData, &QPushButton::clicked, this, &MainWindow::onEvenementDataBtnClicked);
    connect(ui->locatairesData, &QPushButton::clicked, this, &MainWindow::onLocatairesDataBtnClicked);
    /*onlocataireReportBtnClicked*/
    connect(ui->locataireReport, &QPushButton::clicked, this, &MainWindow::onlocataireReportBtnClicked);
    connect(ui->transactionReport, &QPushButton::clicked, this, &MainWindow::ontransactionReportBtnClicked);

    connect(ui->reclamationReport, &QPushButton::clicked, this, &MainWindow::onreclamationReportBtnClicked);


    connect(ui->reclamationData, &QPushButton::clicked, this, &MainWindow::onReclamationDataBtnClicked);
    connect(ui->transactionData, &QPushButton::clicked, this, &MainWindow::onTransactionDataBtnClicked);
    connect(ui->visitorsData, &QPushButton::clicked, this, &MainWindow::onVisitorsDataBtnClicked);
    connect(ui->evenementData, &QPushButton::clicked, this, &MainWindow::onEvenementDataBtnClicked);
    connect(ui->evenementReport, &QPushButton::clicked, this, &MainWindow::onevenementReportBtnClicked);
    connect(ui->calendrier, &QPushButton::clicked, this, &MainWindow::onCalendrierBtnClicked);
    /* home data widget */



    connect(ui->reportBtn_2, &QPushButton::clicked, this, &MainWindow::onReportBtnClicked);
    connect(ui->moreMenuBtn, &QPushButton::clicked, this, &MainWindow::onMoreMenuBtnClicked);
    connect(ui->profileMenuBtn, &QPushButton::clicked, this, &MainWindow::onProfileMenuBtnClicked);
    connect(ui->closeRightMenuBtn, &QPushButton::clicked, this, &MainWindow::onCloseRightMenuClicked);
    connect(ui->notificationBtn, &QPushButton::clicked, this, [this]() {
        showNotification("Message de notification par défaut");
    });
    connect(ui->closeNotificationBtn, &QPushButton::clicked, this, &MainWindow::onCloseNotificationBtnClicked);
    /* amri */
    connect(ui->resetForm, &QPushButton::clicked, this, &MainWindow::onResetFormClicked);
    connect(ui->submitForm, &QPushButton::clicked, this, &MainWindow::onSubmitFormClicked);
    connect(ui->fetchDataTableBtn, &QPushButton::clicked, this, &MainWindow::onFetchDataTableBtnClicked);
    connect(ui->pdfBtn, &QPushButton::clicked, this, &MainWindow::onPdfBtnClicked);
    connect(ui->excelBtn, &QPushButton::clicked, this, &MainWindow::onExcelBtnClicked);
    connect(ui->searchField, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    connect(ui->stackedWidget_3, &QStackedWidget::currentChanged, this, &MainWindow::onPageChanged);
    connect(ui->dataTable->horizontalHeader(), &QHeaderView::sectionClicked, this, &MainWindow::onColumnHeaderClicked);
    connect(ui->sortBtn, &QPushButton::clicked, this, &MainWindow::onSortButtonClicked);
    connect(ui->statsBtn_2, &QPushButton::clicked, this, &MainWindow::onStatsBtnClicked);
    connect(ui->backBtn, &QPushButton::clicked, this, &MainWindow::onBackBtnClicked);
    connect(ui->ajoutautoBtn, &QPushButton::clicked, this, &MainWindow::onAjoutAutoClicked);
    // Ajoutez cette ligne dans le constructeur après avoir initialisé l'UI
    connect(ui->sms, &QPushButton::clicked, this, &MainWindow::onSmsButtonClicked);
    ui->sms->setStyleSheet(
        "QPushButton {"
        "   background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0,"
        "               stop:0 #3498db, stop:1 #2980b9);"
        "   color: white;"
        "   border: none;"
        "   border-radius: 8px;"
        "   padding: 0px 16px;"         // Padding moyen
        "   min-width: 48px;"           // Largeur minimale moyenne
        "   min-height: 36px;"          // Hauteur minimale moyenne
        "   max-width: 90px;"           // Largeur maximale moyenne
        "   max-height: 44px;"          // Hauteur maximale moyenne
        "   font-size: 15px;"           // Police moyenne
        "   font-family: 'Segoe UI', Arial;"
        "   font-weight: 600;"
        "   letter-spacing: 0.5px;"
        "   transition: all 0.3s cubic-bezier(0.4, 0, 0.2, 1);"
        "   box-shadow: 0 2px 4px rgba(0,0,0,0.1);"
        "}"
        "QPushButton:hover {"
        "   background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0,"
        "               stop:0 #2980b9, stop:1 #2472a4);"
        "   box-shadow: 0 4px 8px rgba(0,0,0,0.15);"
        "   transform: translateY(-1px);"
        "}"
        "QPushButton:pressed {"
        "   background: #1a5f8c;"
        "   transform: translateY(1px);"
        "   box-shadow: 0 1px 2px rgba(0,0,0,0.1);"
        "}"
        "QPushButton::menu-indicator {"
        "   image: none;"
        "}"
        );
    if (ui->sms->parentWidget() && ui->sms->parentWidget()->layout()) {
        ui->sms->parentWidget()->layout()->setAlignment(ui->sms, Qt::AlignRight);
    }
    ui->ajoutautoBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #3498db;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 5px;"
        "   padding: 10px 15px;"
        "   transition: all 0.3s ease;"
        "}"
        "QPushButton:hover {"
        "   background-color: #2980b9;"
        "   transform: translateY(-2px);"
        "   box-shadow: 0 4px 8px rgba(0,0,0,0.1);"
        "}"
        );



    /*    // Dans le constructeur par exemple :
arduinoHandler = new ArduinoHandler("COM5", this);
    arduinoHandler->connectArduino();
    connect(arduinoHandler, &ArduinoHandler::connectionStatusChanged, this, [this](bool connected) {
        showNotification(connected ? "Arduino connecté" : "Arduino déconnecté");
    });





if (arduinoHandler->connectArduino() == 0) {
    qDebug() << "Connexion Arduino établie";
} else {
    showNotification("Échec de connexion à l'Arduino");
}

// Vérification périodique (optionnel)
QTimer *arduinoCheckTimer = new QTimer(this);
connect(arduinoCheckTimer, &QTimer::timeout, this, [this]() {
    bool isConnected = arduinoHandler->checkArduinoConnection();
    ui->arduinoStatusLabel->setText(isConnected ? "🟢 Connecté" : "🔴 Déconnecté");
});
arduinoCheckTimer->start(5000);

}
void MainWindow::sendToArduino(const QString &data)
{
    if (arduinoHandler->isSerialPortOpen()) {
        arduinoHandler->writeToArduino(data.toUtf8());
    } else {
        showNotification("Impossible d'envoyer - Port série fermé");
    }
}

bool MainWindow::isArduinoConnected() const
{
    return arduinoHandler && arduinoHandler->isSerialPortOpen() && arduinoHandler->checkArduinoConnection();
}*/



    /*
void MainWindow::fonction_arduino()
{
    QByteArray data = A.read_from_arduino();
    QString dataFromArduino = QString::fromUtf8(data).trimmed(); // Convert data to QString
    qDebug()<<dataFromArduino;

    if (!dataFromArduino.isEmpty())
    {
        if (dataFromArduino == "1")
        {


            QSqlQuery query;
            query.prepare("SELECT STATUT,NOM_BOUTIQUE FROM BOUTIQUE WHERE ID_BOUTIQUE='999' ");

            if (query.exec() && query.next())
            {
                QString statut = query.value(0).toString(); // status du  boutique true ou false
                QString nom = query.value(1).toString();
                counteur++;

                if(statut=="false")
                {
                    if(counteur==1)
                    {
                        QMessageBox msgBox;
                        msgBox.setWindowTitle("Alerte");
                        msgBox.setText("Il y a mouvement dans la boutique " + nom + "!");
                        msgBox.setIcon(QMessageBox::Warning);

                        // Apply stylesheet
                        msgBox.setStyleSheet("QLabel {"
                                             "   color: red;"
                                             "   font-weight: bold;"
                                             "   font-size: 14px;"
                                             "}"
                                             "QPushButton {"
                                             "   background-color: #f5c542;"
                                             "   color: black;"
                                             "   padding: 5px;"
                                             "   border-radius: 5px;"
                                             "}"
                                             "QPushButton:hover {"
                                             "   background-color: #ffd700;"
                                             "}");

                        msgBox.exec();                    }

                    QString message = QString::number(1); // Convert count to QString
                    QByteArray dataToSend = message.toUtf8(); // Convert QString to QByteArray
                    qDebug() << message;

                    // Send each character to the Arduino
                    for (char c : dataToSend)
                    {
                        QByteArray byteArray;
                        byteArray.append(c); // Create a QByteArray for the character
                        A.write_to_arduino(byteArray); // Send the character to Arduino
                    }

                    QSqlQuery query;
                    query.prepare("SELECT L.NOM, L.EMAIL "
                                  "FROM LOCATAIRES L "
                                  "JOIN LOUER LO ON L.ID_LOCATAIRES = LO.ID_LOCATAIRES "
                                  "JOIN BOUTIQUE B ON LO.ID_BOUTIQUE = B.ID_BOUTIQUE "
                                  "WHERE B.ID_BOUTIQUE = '999'");

                    if(query.exec() && query.next())
                    {
                        QString nom=query.value(0).toString();
                        QString email=query.value(1).toString();

                        mailer::sendEmail(email,"Alerte", "Il ya mouvement dans votre boutique "+nom);
                    }

                }
                // Prepare query to count commandes for the supplier
                /*  QSqlQuery countQuery;
                countQuery.prepare("SELECT COUNT(*) FROM COMMANDESFOURNISSEUR WHERE ID_F = :id");
                countQuery.bindValue(":id", id);

                if (countQuery.exec() && countQuery.next())
                {
                    int count = countQuery.value(0).toInt(); // Get count
                    QString message = QString::number(count); // Convert count to QString
                    QByteArray dataToSend = message.toUtf8(); // Convert QString to QByteArray
                    qDebug() << message;

                    // Send each character to the Arduino
                    for (char c : dataToSend)
                    {
                        QByteArray byteArray;
                        byteArray.append(c); // Create a QByteArray for the character
                        A.write_to_arduino(byteArray); // Send the character to Arduino
                    }

                    // Send the termination character '/'
                    QByteArray endByteArray = "/";
                    A.write_to_arduino(endByteArray); // Send the '/' character

                    QMessageBox::information(this, "Succès", "L'UID existe et le nombre de commandes a été envoyé !");
                }
                else
                {
                    QMessageBox::warning(this, "Erreur", "Erreur lors de la vérification des commandes.");
                }
            }
            else
            {
                QMessageBox::warning(this, "Erreur", "L'UID n'existe pas !");
            }

    // Reset code after processing
//}}
//}
//}

*/

    // Aligner le bouton à droite dans son layout parent
    if (ui->ajoutautoBtn->parentWidget() && ui->ajoutautoBtn->parentWidget()->layout()) {
        ui->ajoutautoBtn->parentWidget()->layout()->setAlignment(ui->ajoutautoBtn, Qt::AlignRight);
    }

    QStringList headers = {"ID", "Nom", "Date Début", "Date Fin", "Contact", "Activité", "Statut", "Actions"};
    ui->dataTable->setColumnCount(8);
    ui->dataTable->setHorizontalHeaderLabels(headers);
    ui->dataTable->horizontalHeader()->setStretchLastSection(true);
    ui->dataTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->sortBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: black;"
        "   color: white;"
        "   border: 1px solid white;"
        "   border-radius: 5px;"
        "   padding: 5px 10px;"
        "}"
        "QPushButton:hover {"
        "   background-color: white;"
        "   color: black;"
        "}"
        );

    setupSMSIntegration();
    QTimer::singleShot(100, this, &MainWindow::onFetchDataTableBtnClicked);
    /* amri */

    /*triki*/
    //***********************************************form1*******************************************************//
    connect(ui->resetForm_3triki, &QPushButton::clicked, this, &MainWindow::onresetFormClickedtriki);
    connect(ui->submitForm_3triki, &QPushButton::clicked, this, &MainWindow::onSubmitFormClickedtriki);
    connect(ui->current_2triki, &QRadioButton::clicked, this, &MainWindow::onCurrentRadioClickedtriki); // Connect the radio button click to set the text immediately

    connect(ui->fetchDataTableBtntriki_2, &QPushButton::clicked, this, &MainWindow::onfetchDataTableBtnClickedtriki);
    //************************************** export to pdf excel***********************************************//
    connect(ui->pdfBtntriki, &QPushButton::clicked, this, &MainWindow::onpdfBtnClickedtriki);
    connect(ui->excelBtntriki, &QPushButton::clicked, this, &MainWindow::onexcelBtnClickedtriki);
    connect(ui->GenerateStatisticsGraphBtntriki , &QPushButton::clicked, this, &MainWindow::onGenerateStatisticsGraphBtnClickedtriki);
    connect(ui->circl_stattriki , &QPushButton::clicked, this, &MainWindow::onGeneratePieChartBtnClickedtriki);
    connect(ui->PredictiveAnalysisBtn, &QPushButton::clicked, this, &MainWindow::onPredictiveAnalysisBtnClickedtriki);

    connect(ui->search_linetriki, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChangedtriki);
    QTimer::singleShot(0, this, SLOT(onfetchDataTableBtnClicked()));
    QTimer *refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &MainWindow::onfetchDataTableBtnClickedtriki);
    refreshTimer->start(30000);


    //***********************************************form1*******************************************************//
    connect(ui->adem_resetForm, &QPushButton::clicked, this, &MainWindow::adem_onresetFormClicked);
    connect(ui->adem_submitForm , &QPushButton::clicked, this, &MainWindow::adem_onSubmitFormClicked);
    connect(ui->adem_fetchDataTableBtn, &QPushButton::clicked, this, &MainWindow::adem_onfetchDataTableBtnClicked);
    //************************************** export to pdf excel***********************************************//
    connect(ui->adem_pdfBtn, &QPushButton::clicked, this, &MainWindow::adem_onpdfBtnClicked);
    connect(ui->adem_excelBtn, &QPushButton::clicked, this, &MainWindow::adem_onexcelBtnClicked);


    //connect(ui->chatInputtriki, &QLineEdit::returnPressed, this, &MainWindow::onChatMessageSenttriki);
    //connect(ui->sendButtontriki, &QPushButton::clicked, this, &MainWindow::onChatMessageSenttriki);*/

    /*triki*/
    /*feres*/
    // Connect form buttons
    connect(ui->resetFormferes, &QPushButton::clicked, this, &MainWindow::onresetFormClickedferes);
    connect(ui->submitFormferes, &QPushButton::clicked, this, &MainWindow::onSubmitFormClickedferes);
    connect(ui->fetchDataTableBtnferes, &QPushButton::clicked, this, &MainWindow::onFetchDataClickedferes);

    // Connect search functionality
    connect(ui->lineEdit_7, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChangedferes);
    // Dans le constructeur ou la méthode d'initialisation
    //connect(ui->trierBtnferes, &QPushButton::clicked, this, &MainWindow::onSortButtonClickedferes);
    connect(ui->statsBtnferes, &QPushButton::clicked, this, &MainWindow::onStatsBtnClicked);
    // Dans le constructeur MainWindow
    //  QPushButton *pdfButton = new QPushButton("Export PDF");
    //QPushButton *excelButton = new QPushButton("Export Excel");



    // Ajoutez-les à votre layout
    // Just connect the existing buttons (no need to create new ones)
    //connect(ui->pdfBtnferes, &QPushButton::clicked, this, &MainWindow::exportToPDFferes);
    connect(ui->excelBtnferes, &QPushButton::clicked, this, &MainWindow::exportToExcelferes);
    // Dans le constructeur MainWindow
    // connect(ui->excelBtn, &QPushButton::clicked, this, &MainWindow::exportToExcelferes);



    // 👉 Appel de l'affichage automatique des données



    connect(ui->employerData, &QPushButton::clicked, this, &MainWindow::onremployerDataBtnClicked);
    connect(ui->employerReport, &QPushButton::clicked, this, &MainWindow::onemployerReportBtnClicked);

    //arduino

    /****************************LIWA***************************/

    connect(ui->resetForm, &QPushButton::clicked, this, &MainWindow::onresetFormClickedLiwa);
    connect(ui->submitForm , &QPushButton::clicked, this, &MainWindow::onSubmitFormClickedLiwa);

    connect(ui->fetchDataTableBtn, &QPushButton::clicked, this, &MainWindow::onfetchDataTableBtnClickedLiwa);
    //************************************** export to pdf excel***********************************************//
    connect(ui->pdfBtn, &QPushButton::clicked, this, &MainWindow::onpdfBtnClickedLiwa);
    connect(ui->excelBtn, &QPushButton::clicked, this, &MainWindow::onexcelBtnClickedLiwa);

    connect(ui->lineEdit_7, &QLineEdit::textChanged, this, [this]() {
        applySearchFilter(ui->lineEdit_7->text());
    });
    ui->dataTable->setSortingEnabled(true);

    connect(ui->calendar, &QCalendarWidget::clicked, this, &MainWindow::loadEventsForDate);
    connect(ui->historic, &QPushButton::clicked, this, &MainWindow::on_Historic_clicked);
    connect(ui->btnShowStatistics, &QPushButton::clicked, this, &MainWindow::on_btnShowStatistics_clickedLiwa);




    /****************************LIWA***************************/


    /***************************MOEMEN***************************/

    connect(ui->fetchDataTableBtnmoemen, &QPushButton::clicked, this, &MainWindow::onfetchDataTableBtnClickedmoemen);
    //***********************************************form1*******************************************************//
    connect(ui->resetFormmoemen, &QPushButton::clicked, this, &MainWindow::onresetFormClickedmoemen);
    connect(ui->submitFormmoemen , &QPushButton::clicked, this, &MainWindow::onSubmitFormClickedmoemen);
    connect(ui->BoutiqueReport , &QPushButton::clicked,this, &MainWindow::onBoutiqueReportBtnClicked);
    connect(ui->excelBtnmoemen , &QPushButton::clicked,this, &MainWindow::on_excelBtn_clickedmoemen);
    connect(ui->pdfBtnmoemen , &QPushButton::clicked,this, &MainWindow::on_pdfBtn_clickedmoemen);
    connect(ui->cherchermoemen , &QPushButton::clicked,this, &MainWindow::on_chercher_clickedmoemen);
    //connect(ui->trier, &QComboBox::SizeAdjustPolicy,this, &MainWindow::on_trier_activatedmoemen);


 /*   QPushButton *statButton = new QPushButton("Stat", this);
    statButton->setObjectName("statButton");  // Important pour la connexion automatique
*/
    // Connecter le signal clicked() au slot approprié
    connect(ui->statButtonmoemen, &QPushButton::clicked, this,  &::MainWindow::on_stat_clickedmoemen);




    /***************************MOEMEN***************************/






}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::validateField(const QString& fieldName, const QString& value, int column)
{
    bool isValid = true;
    QString errorMessage;

    if (value.isEmpty()) {
        errorMessage = "Le champ " + fieldName + " ne peut pas être vide!";
        isValid = false;
    }
    else {
        switch(column) {
        case 0:
            if (!QRegularExpression("^\\d+$").match(value).hasMatch()) {
                errorMessage = "L'ID doit être un nombre!";
                isValid = false;
            }
            break;
        case 1:
            if (!QRegularExpression("^[a-zA-ZÀ-ÿ\\s\\-]+$").match(value).hasMatch()) {
                errorMessage = "Le nom ne doit contenir que des lettres!";
                isValid = false;
            }
            break;
        case 4:
            if (!QRegularExpression("^[0-9]{8}$").match(value).hasMatch()) {
                errorMessage = "Le contact doit contenir 8 chiffres!";
                isValid = false;
            }
            break;
        case 2:
        case 3:
            if (!QDate::fromString(value, "yyyy-MM-dd").isValid()) {
                errorMessage = "Format de date invalide! Utilisez YYYY-MM-DD";
                isValid = false;
            }
            break;
        }
    }

    if (!isValid) {
        showNotification(errorMessage);
    }

    return isValid;
}

void MainWindow::toggleMenu()
{
    QPropertyAnimation *animation = new QPropertyAnimation(leftMenu, "minimumWidth");
    animation->setDuration(300);

    if (!menuExpanded) {
        animation->setStartValue(leftMenu->width());
        animation->setEndValue(140);
    } else {
        animation->setStartValue(leftMenu->width());
        animation->setEndValue(50);
    }

    animation->start();
    menuExpanded = !menuExpanded;

    if (menuExpanded) {
        ui->menuBtn->setIcon(QIcon(":/Icon/src/chevron-left.svg"));
    } else {
        ui->menuBtn->setIcon(QIcon(":/Icon/src/align-justify.svg"));
    }
}

void MainWindow::closeWindow() { QApplication::quit(); }
void MainWindow::minimizeWindow() { showMinimized(); }

void MainWindow::restoreWindow()
{
    if (isMaximized) {
        showNormal();
        isMaximized = false;
        ui->restoreBtn->setIcon(QIcon(":/Icon/src/square.svg"));
    } else {
        showMaximized();
        isMaximized = true;
        ui->restoreBtn->setIcon(QIcon(":/Icon/src/copy.svg"));
    }
}

void MainWindow::onSettingsClicked()
{
    QPropertyAnimation *animation = new QPropertyAnimation(centerMenuContainer, "minimumWidth");
    animation->setDuration(300);
    animation->setStartValue(centerMenuContainer->width());
    animation->setEndValue(200);
    animation->start();
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::showInformationPage()
{
    QPropertyAnimation *animation = new QPropertyAnimation(centerMenuContainer, "minimumWidth");
    animation->setDuration(300);
    animation->setStartValue(centerMenuContainer->width());
    animation->setEndValue(200);
    animation->start();
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::showHelpPage()
{
    QPropertyAnimation *animation = new QPropertyAnimation(centerMenuContainer, "minimumWidth");
    animation->setDuration(300);
    animation->setStartValue(centerMenuContainer->width());
    animation->setEndValue(200);
    animation->start();
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::onCloseCenterMenuClicked()
{
    QPropertyAnimation *animation = new QPropertyAnimation(centerMenuContainer, "minimumWidth");
    animation->setDuration(300);
    animation->setStartValue(centerMenuContainer->width());
    animation->setEndValue(0);
    animation->start();
}

void MainWindow::onHomeBtnClicked() { ui->stackedWidget_3->setCurrentIndex(0); }
void MainWindow::onDataBtnClicked() { ui->stackedWidget_3->setCurrentIndex(1); // Change vers la page des données}
    onFetchDataTableBtnClicked(); }
void MainWindow::onlocataireReportBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(2); //Transaction Page  c
}
void MainWindow::ontransactionReportBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(12); //Transaction Page  c
}
void MainWindow::onevenementReportBtnClicked(){
    ui->stackedWidget_3->setCurrentIndex(5);
}
void MainWindow::onreclamationReportBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(15); //Transaction Page  c
}
void MainWindow::onemployerReportBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(17); //Transaction Page  c
}

void MainWindow::onBoutiqueReportBtnClicked(){
    ui->stackedWidget_3->setCurrentIndex(22); //Transaction Page  c
}

/*****************************************data******************************************/
void MainWindow::onTransactionDataBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(3); //Transaction Page  c
}
void MainWindow::onBoutiqueDataBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(21); //Transaction Page  c
}
void MainWindow::onLocatairesDataBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(1); //Transaction Page  c
}
void MainWindow::onEmployerDataBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(6); //Transaction Page  c
}
void MainWindow::onReclamationDataBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(6); //reclamationPage
}
void MainWindow::onEvenementDataBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(19); //Transaction Page  c   calendrier 20
}
void MainWindow::onCalendrierBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(20); //Transaction Page  c   calendrier 20
}

void MainWindow::onVisitorsDataBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(18); //Transaction Page
}

void MainWindow::onremployerDataBtnClicked() {
    ui->stackedWidget_3->setCurrentIndex(16); //Transaction Page  c
}






/*****************************************data******************************************/
void MainWindow::onReportBtnClicked() { ui->stackedWidget_3->setCurrentIndex(11); }
void MainWindow::on_Historic_clicked()
{
    // SQL query to fetch event data (adjusted to your actual table/column names)
    QString queryStr = "SELECT ID_EVENEMENT, NOM, DESCRIPTION, TO_CHAR(DATE_DEBUT, 'YYYY-MM-DD') AS DATE_DEBUT, TO_CHAR(DATE_FIN, 'YYYY-MM-DD') AS DATE_FIN FROM EVENEMENT";

    // Create a query object
    QSqlQuery query;

    // Execute the query
    if (!query.exec(queryStr)) {
        QMessageBox::warning(this, "Error", "Failed to execute query: " + query.lastError().text());
        return;
    }

    // String to accumulate the results
    QString resultString;

    // Loop through the result set
    while (query.next()) {
        // Fetching column values
        QString evenementID = query.value("ID_EVENEMENT").toString();
        QString evenementName = query.value("NOM").toString();
        QString evenementDescription = query.value("DESCRIPTION").toString();
        QString evenementStartDate = query.value("DATE_DEBUT").toString();
        QString evenementEndDate = query.value("DATE_FIN").toString();

        // Build a formatted string to display in the text browser
        resultString.append("Event ID: " + evenementID + "\n");
        resultString.append("Name: " + evenementName + "\n");
        resultString.append("Description: " + evenementDescription + "\n");
        resultString.append("Start Date: " + evenementStartDate + "\n");
        resultString.append("End Date: " + evenementEndDate + "\n");
        resultString.append("---------------\n");
    }

    // If no results were returned
    if (resultString.isEmpty()) {
        resultString = "No events found.";
    }

    // Display the result in the text browser
    ui->textBrowser->setText(resultString);
}
void MainWindow::onMoreMenuBtnClicked()
{
    QPropertyAnimation *animation = new QPropertyAnimation(ui->rightMenuContainer, "maximumWidth");
    animation->setDuration(300);
    animation->setStartValue(ui->rightMenuContainer->width());
    animation->setEndValue(200);
    animation->start();
    ui->stackedWidget_2->setCurrentIndex(1);
}

void MainWindow::onProfileMenuBtnClicked()
{
    QPropertyAnimation *animation = new QPropertyAnimation(ui->rightMenuContainer, "maximumWidth");
    animation->setDuration(300);
    animation->setStartValue(ui->rightMenuContainer->width());
    animation->setEndValue(200);
    animation->start();
    ui->stackedWidget_2->setCurrentIndex(0);
}

void MainWindow::onCloseRightMenuClicked()
{
    QPropertyAnimation *animation = new QPropertyAnimation(ui->rightMenuContainer, "maximumWidth");
    animation->setDuration(300);
    animation->setStartValue(ui->rightMenuContainer->width());
    animation->setEndValue(0);
    animation->start();
}


void MainWindow::onCloseNotificationBtnClicked()
{
    if (!popupNotificationContainer) {
        qDebug() << "popupNotificationContainer is null!";
        return;
    }
    popupNotificationContainer->hide();
}

void MainWindow::onResetFormClicked()
{
    ui->id->clear();
    ui->nom->clear();
    ui->contact->clear();
    ui->date->setText(QDate::currentDate().toString("yyyy-MM-dd"));
    ui->date_fin->setText(QDate::currentDate().addMonths(1).toString("yyyy-MM-dd"));
    ui->statut->clear();
    ui->activite->clear();
}

void MainWindow::onSubmitFormClicked()
{
    QString id = ui->id->text();
    QString nom = ui->nom->text();
    QString date_debut = ui->date->text();
    QString date_fin = ui->date_fin->text();
    QString contact = ui->contact->text();
    QString activite = ui->activite->text();
    QString statut = ui->statut->text();

    if (!validateField("ID", id, 0) || !validateField("Nom", nom, 1) ||
        !validateField("Date Début", date_debut, 2) || !validateField("Date Fin", date_fin, 3) ||
        !validateField("Contact", contact, 4) || activite.isEmpty() || statut.isEmpty()) {
        return;
    }

    QDate debut = QDate::fromString(date_debut, "yyyy-MM-dd");
    QDate fin = QDate::fromString(date_fin, "yyyy-MM-dd");

    if (debut > fin) {
        showNotification("La date de fin doit être postérieure à la date de début!");
        return;
    }

    Locataires locataire(id.toStdString(), nom.toStdString(), date_debut.toStdString(),
                         date_fin.toStdString(), contact.toStdString(), activite.toStdString(), statut.toStdString());

    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT id FROM LOCATAIRES WHERE id = ?");
    checkQuery.addBindValue(id.toInt());

    if (checkQuery.exec() && checkQuery.next()) {
        if (locataire.update_locataires()) {
            showNotification("Locataire mis à jour avec succès!");
            onFetchDataTableBtnClicked();
        } else {
            showNotification("Erreur lors de la mise à jour du locataire!");
        }
    } else {
        if (locataire.ajouter_locataire()) {
            showNotification("Locataire ajouté avec succès!");
            onResetFormClicked();
            onFetchDataTableBtnClicked();
        } else {
            showNotification("Erreur lors de l'ajout du locataire!");
        }
    }
}

void MainWindow::onFetchDataTableBtnClicked()
{
    Locataires locataire;
    QSqlQuery query = locataire.afficher_locataires();

    if (!query.isActive()) {
        showNotification("Erreur lors de la récupération des données: " + query.lastError().text());
        return;
    }

    ui->dataTable->setRowCount(0);

    while (query.next()) {
        int row = ui->dataTable->rowCount();
        ui->dataTable->insertRow(row);

        for (int col = 0; col < 7; col++) {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(col).toString());
            item->setFlags(item->flags() ^ Qt::ItemIsEditable);
            ui->dataTable->setItem(row, col, item);
        }

        QPushButton *updateBtn = new QPushButton();
        updateBtn->setIcon(QIcon(":/Icon/src/edit.svg"));
        updateBtn->setToolTip("Modifier");
        updateBtn->setStyleSheet(
            "QPushButton {"
            "   background-color: #4CAF50;"
            "   border: none;"
            "   border-radius: 4px;"
            "   padding: 5px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #45a049;"
            "}"
            );

        QPushButton *deleteBtn = new QPushButton();
        deleteBtn->setIcon(QIcon(":/Icon/src/trash.svg"));
        deleteBtn->setToolTip("Supprimer");
        deleteBtn->setStyleSheet(
            "QPushButton {"
            "   background-color: #f44336;"
            "   border: none;"
            "   border-radius: 4px;"
            "   padding: 5px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #d32f2f;"
            "}"
            );

        QPushButton *quittanceBtn = new QPushButton();
        quittanceBtn->setIcon(QIcon(":/Icon/src/file-text.svg"));
        quittanceBtn->setToolTip("Générer quittance");
        quittanceBtn->setStyleSheet(
            "QPushButton {"
            "   background-color: #17a2b8;"
            "   border: none;"
            "   border-radius: 4px;"
            "   padding: 5px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #138496;"
            "}"
            );

        QWidget *widget = new QWidget();
        QHBoxLayout *layout = new QHBoxLayout(widget);
        layout->addWidget(updateBtn);
        layout->addWidget(deleteBtn);
        layout->addWidget(quittanceBtn);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(5);
        widget->setLayout(layout);

        ui->dataTable->setCellWidget(row, 7, widget);

        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {
            QTableWidgetItem *idItem = ui->dataTable->item(row, 0);
            if (!idItem) return;

            QString idStr = idItem->text();
            bool ok;
            int id = idStr.toInt(&ok);

            if (!ok) {
                showNotification("ID invalide!");
                return;
            }

            QMessageBox msgBox;
            msgBox.setStyleSheet(R"(
                QMessageBox {
                    background-color: #f8f9fa;
                    border: 1px solid #dee2e6;
                    border-radius: 8px;
                    font-family: 'Segoe UI', Arial, sans-serif;
                    min-width: 300px;
                }
                QMessageBox QLabel {
                    color: #212529;
                    font-size: 14px;
                    padding: 15px;
                }
                QMessageBox QPushButton {
                    background-color: #6c757d;
                    color: white;
                    border: none;
                    border-radius: 4px;
                    padding: 8px 16px;
                    min-width: 80px;
                    font-size: 13px;
                }
                QMessageBox QPushButton:hover {
                    background-color: #5a6268;
                }
                QMessageBox QPushButton:focus {
                    outline: none;
                    box-shadow: 0 0 0 2px rgba(108, 117, 125, 0.3);
                }
                QMessageBox QPushButton[text="Oui"] {
                    background-color: #28a745;
                }
                QMessageBox QPushButton[text="Oui"]:hover {
                    background-color: #218838;
                }
                QMessageBox QPushButton[text="Non"] {
                    background-color: #dc3545;
                }
                QMessageBox QPushButton[text="Non"]:hover {
                    background-color: #c82333;
                }
            )");

            msgBox.setText("Voulez-vous vraiment supprimer ce locataire?");
            QPushButton *yesButton = msgBox.addButton("Oui", QMessageBox::YesRole);
            QPushButton *noButton = msgBox.addButton("Non", QMessageBox::NoRole);
            msgBox.setDefaultButton(noButton);

            msgBox.exec();

            if (msgBox.clickedButton() == yesButton) {
                Locataires locataire;
                if (locataire.delete_locataire(id)) {
                    showNotification("Locataire supprimé avec succès!");
                    ui->dataTable->removeRow(row);
                } else {
                    showNotification("Erreur lors de la suppression du locataire!");
                }
            }
        });

        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            QTableWidgetItem *idItem = ui->dataTable->item(row, 0);
            if (!idItem) return;

            QDialog dialog(this);
            dialog.setWindowTitle("Modifier Locataire");
            QFormLayout *form = new QFormLayout(&dialog);

            dialog.setStyleSheet(
                "QDialog {"
                "   background-color: #f8f9fa;"
                "}"
                "QLabel {"
                "   color: #212529;"
                "   font-weight: bold;"
                "}"
                "QLineEdit {"
                "   border: 1px solid #ced4da;"
                "   border-radius: 4px;"
                "   padding: 6px;"
                "   min-width: 200px;"
                "}"
                "QLineEdit:invalid {"
                "   border: 1px solid #dc3545;"
                "   background-color: #fff3f3;"
                "}"
                );

            QString id = ui->dataTable->item(row, 0)->text();
            QString currentNom = ui->dataTable->item(row, 1)->text();
            QString currentDateDebut = ui->dataTable->item(row, 2)->text();
            QString currentDateFin = ui->dataTable->item(row, 3)->text();
            QString currentContact = ui->dataTable->item(row, 4)->text();
            QString currentActivite = ui->dataTable->item(row, 5)->text();
            QString currentStatut = ui->dataTable->item(row, 6)->text();

            QLineEdit *nomEdit = new QLineEdit(currentNom);
            QLineEdit *dateDebutEdit = new QLineEdit(currentDateDebut);
            QLineEdit *dateFinEdit = new QLineEdit(currentDateFin);
            QLineEdit *contactEdit = new QLineEdit(currentContact);
            QLineEdit *activiteEdit = new QLineEdit(currentActivite);
            QLineEdit *statutEdit = new QLineEdit(currentStatut);

            QRegularExpressionValidator *nomValidator = new QRegularExpressionValidator(QRegularExpression("^[a-zA-ZÀ-ÿ\\s\\-]+$"), nomEdit);
            QRegularExpressionValidator *contactValidator = new QRegularExpressionValidator(QRegularExpression("^[0-9]{8}$"), contactEdit);
            QRegularExpressionValidator *dateValidator = new QRegularExpressionValidator(QRegularExpression("^\\d{4}-\\d{2}-\\d{2}$"), dateDebutEdit);

            nomEdit->setValidator(nomValidator);
            contactEdit->setValidator(contactValidator);
            dateDebutEdit->setValidator(dateValidator);
            dateFinEdit->setValidator(dateValidator);

            form->addRow("Nom:", nomEdit);
            form->addRow("Date Début (YYYY-MM-DD):", dateDebutEdit);
            form->addRow("Date Fin (YYYY-MM-DD):", dateFinEdit);
            form->addRow("Contact:", contactEdit);
            form->addRow("Activité:", activiteEdit);
            form->addRow("Statut:", statutEdit);

            QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
            buttonBox.setStyleSheet(
                "QPushButton {"
                "   padding: 8px 16px;"
                "   border-radius: 4px;"
                "   min-width: 80px;"
                "}"
                "QPushButton[text='OK'] {"
                "   background-color: #28a745;"
                "   color: white;"
                "}"
                "QPushButton[text='OK']:hover {"
                "   background-color: #218838;"
                "}"
                "QPushButton[text='Cancel'] {"
                "   background-color: #6c757d;"
                "   color: white;"
                "}"
                "QPushButton[text='Cancel']:hover {"
                "   background-color: #5a6268;"
                "}"
                );
            form->addRow(&buttonBox);

            QObject::connect(&buttonBox, &QDialogButtonBox::accepted, [&]() {
                bool isValid = true;
                QString errorMessage;

                if (nomEdit->text().isEmpty()) {
                    errorMessage = "Le nom ne peut pas être vide!";
                    isValid = false;
                } else if (!nomEdit->hasAcceptableInput()) {
                    errorMessage = "Le nom ne doit contenir que des lettres!";
                    isValid = false;
                }

                if (contactEdit->text().isEmpty()) {
                    errorMessage = "Le contact ne peut pas être vide!";
                    isValid = false;
                } else if (!contactEdit->hasAcceptableInput()) {
                    errorMessage = "Le contact doit contenir 8 chiffres!";
                    isValid = false;
                }

                if (activiteEdit->text().isEmpty()) {
                    errorMessage = "L'activité ne peut pas être vide!";
                    isValid = false;
                }

                if (statutEdit->text().isEmpty()) {
                    errorMessage = "Le statut ne peut pas être vide!";
                    isValid = false;
                }

                QDate debut = QDate::fromString(dateDebutEdit->text(), "yyyy-MM-dd");
                QDate fin = QDate::fromString(dateFinEdit->text(), "yyyy-MM-dd");

                if (!debut.isValid() || !fin.isValid()) {
                    errorMessage = "Format de date invalide! Utilisez YYYY-MM-DD";
                    isValid = false;
                } else if (debut > fin) {
                    errorMessage = "La date de fin doit être postérieure à la date de début!";
                    isValid = false;
                }

                if (!isValid) {
                    showNotification(errorMessage);
                    return;
                }

                Locataires locataire(
                    id.toStdString(),
                    nomEdit->text().toStdString(),
                    dateDebutEdit->text().toStdString(),
                    dateFinEdit->text().toStdString(),
                    contactEdit->text().toStdString(),
                    activiteEdit->text().toStdString(),
                    statutEdit->text().toStdString()
                    );

                if (locataire.update_locataires()) {
                    showNotification("Locataire modifié avec succès!");
                    onFetchDataTableBtnClicked();
                    dialog.accept();
                } else {
                    showNotification("Erreur lors de la modification du locataire!");
                }
            });

            QObject::connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

            dialog.exec();
        });

        connect(quittanceBtn, &QPushButton::clicked, this, [this, row]() {
            // Récupérer les données du locataire
            QString id = ui->dataTable->item(row, 0)->text();
            QString nom = ui->dataTable->item(row, 1)->text();
            QString dateDebutStr = ui->dataTable->item(row, 2)->text();
            QString dateFinStr = ui->dataTable->item(row, 3)->text();
            QString contact = ui->dataTable->item(row, 4)->text();

            QDate dateDebut = QDate::fromString(dateDebutStr, "yyyy-MM-dd");
            QDate dateFin = QDate::fromString(dateFinStr, "yyyy-MM-dd");

            // Calculer le montant (vous pouvez adapter cette logique)
            int jours = dateDebut.daysTo(dateFin);
            double montantLoyer = jours * 50.0; // 50 DT par jour comme exemple

            // Demander où sauvegarder le PDF
            QString defaultFileName = "Quittance_" + nom + "_" + QDate::currentDate().toString("yyyyMMdd") + ".pdf";
            QString filePath = QFileDialog::getSaveFileName(this, "Enregistrer la quittance",
                                                            QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/" + defaultFileName,
                                                            "Fichiers PDF (*.pdf)");

            if (filePath.isEmpty()) return;

            // Générer le PDF
            QPdfWriter pdfWriter(filePath);
            pdfWriter.setPageSize(QPageSize(QPageSize::A4));
            pdfWriter.setTitle("Quittance de Loyer - " + nom);

            QPainter painter(&pdfWriter);

            // Styles
            QFont titleFont("Arial", 16, QFont::Bold);
            QFont headerFont("Arial", 12, QFont::Bold);
            QFont normalFont("Arial", 10);

            // En-tête
            painter.setFont(titleFont);
            painter.drawText(QRect(0, 50, pdfWriter.width(), 50), Qt::AlignCenter, "QUITTANCE DE LOYER");

            // Informations locataire/propriétaire
            painter.setFont(headerFont);
            painter.drawText(QRect(50, 150, pdfWriter.width()/2 - 50, 30), "Locataire:");
            painter.drawText(QRect(pdfWriter.width()/2, 150, pdfWriter.width()/2 - 50, 30), Qt::AlignRight, "Propriétaire:");

            painter.setFont(normalFont);
            painter.drawText(QRect(50, 180, pdfWriter.width()/2 - 50, 60), nom + "\nTél: " + contact);
            painter.drawText(QRect(pdfWriter.width()/2, 180, pdfWriter.width()/2 - 50, 60), Qt::AlignRight, "BUY WAY\n123 Rue Principale, Tunis");

            // Détails du paiement
            painter.setFont(headerFont);
            painter.drawText(QRect(50, 280, pdfWriter.width() - 100, 30), "Détails du paiement:");

            QPen linePen(Qt::black, 1, Qt::SolidLine);
            painter.setPen(linePen);
            painter.drawLine(50, 310, pdfWriter.width() - 50, 310);

            painter.setFont(normalFont);
            painter.drawText(QRect(50, 320, pdfWriter.width() - 100, 30), "Période:");
            painter.drawText(QRect(pdfWriter.width()/2, 320, pdfWriter.width()/2 - 50, 30), Qt::AlignRight,
                             dateDebut.toString("dd/MM/yyyy") + " - " + dateFin.toString("dd/MM/yyyy"));

            painter.drawText(QRect(50, 360, pdfWriter.width() - 100, 30), "Montant:");
            painter.drawText(QRect(pdfWriter.width()/2, 360, pdfWriter.width()/2 - 50, 30), Qt::AlignRight,
                             QString::number(montantLoyer, 'f', 2) + " DT");

            painter.drawLine(50, 390, pdfWriter.width() - 50, 390);

            // Total
            painter.setFont(headerFont);
            painter.drawText(QRect(50, 420, pdfWriter.width() - 100, 30), "Total à payer:");
            painter.drawText(QRect(pdfWriter.width()/2, 420, pdfWriter.width()/2 - 50, 30), Qt::AlignRight,
                             QString::number(montantLoyer, 'f', 2) + " DT");

            // Pied de page
            painter.setFont(normalFont);
            painter.drawText(QRect(50, pdfWriter.height() - 100, pdfWriter.width() - 100, 50),
                             "Signature du propriétaire:");
            painter.drawLine(pdfWriter.width() - 200, pdfWriter.height() - 60, pdfWriter.width() - 50, pdfWriter.height() - 60);

            painter.end();

            // Notification
            showNotification("Quittance générée avec succès: " + filePath, "success");

            // Option: envoyer automatiquement par SMS
            QMessageBox::StandardButton reply;
            reply = QMessageBox::question(this, "Envoyer la quittance",
                                          "Voulez-vous envoyer cette quittance par SMS au locataire?",
                                          QMessageBox::Yes|QMessageBox::No);

            if (reply == QMessageBox::Yes) {
                QString message = QString("Bonjour %1,\nVotre quittance de loyer est prête.\nPériode: %2 - %3\nMontant: %4 DT\n\nBUY WAY")
                                      .arg(nom)
                                      .arg(dateDebut.toString("dd/MM/yyyy"))
                                      .arg(dateFin.toString("dd/MM/yyyy"))
                                      .arg(montantLoyer, 0, 'f', 2);

                smsManager->sendSMS("+" + contact, message);
                showNotification("SMS envoyé au locataire", "success");
            }
        });
    }

    connect(ui->dataTable, &QTableWidget::cellDoubleClicked, this, [this](int row, int column) {
        if (column == 0 || column == 7) return;

        QTableWidgetItem *item = ui->dataTable->item(row, column);
        if (!item) return;

        QString oldValue = item->text();
        QString fieldName = ui->dataTable->horizontalHeaderItem(column)->text();

        QInputDialog dialog;
        dialog.setStyleSheet("QInputDialog { background-color: white; color: black; }");
        dialog.setWindowTitle("Modification");
        dialog.setLabelText("Nouvelle valeur pour " + fieldName + ":");
        dialog.setTextValue(oldValue);
        dialog.setTextEchoMode(QLineEdit::Normal);

        if (dialog.exec() == QDialog::Accepted) {
            QString newValue = dialog.textValue();

            if (!newValue.isEmpty() && newValue != oldValue) {
                if (!validateField(fieldName, newValue, column)) {
                    ui->dataTable->item(row, column)->setBackground(QBrush(Qt::red));
                    return;
                }

                if (column == 2 || column == 3) {
                    QTableWidgetItem *otherDateItem = ui->dataTable->item(row, column == 2 ? 3 : 2);
                    if (otherDateItem) {
                        QDate currentDate = QDate::fromString(newValue, "yyyy-MM-dd");
                        QDate otherDate = QDate::fromString(otherDateItem->text(), "yyyy-MM-dd");

                        if (column == 2 && currentDate > otherDate) {
                            showNotification("La date de début doit être antérieure à la date de fin!");
                            return;
                        }
                        else if (column == 3 && currentDate < otherDate) {
                            showNotification("La date de fin doit être postérieure à la date de début!");
                            return;
                        }
                    }
                }

                ui->dataTable->item(row, column)->setBackground(QBrush(Qt::white));
                item->setText(newValue);
                updateDatabaseFromTable(row);
            }
        }
    });

    ui->dataTable->resizeColumnsToContents();
}
void MainWindow::updateDatabaseFromTable(int row)
{
    QTableWidgetItem *idItem = ui->dataTable->item(row, 0);
    if (!idItem) return;

    QString id = idItem->text();
    QString nom = ui->dataTable->item(row, 1)->text();
    QString date_debut = ui->dataTable->item(row, 2)->text();
    QString date_fin = ui->dataTable->item(row, 3)->text();
    QString contact = ui->dataTable->item(row, 4)->text();
    QString activite = ui->dataTable->item(row, 5)->text();
    QString statut = ui->dataTable->item(row, 6)->text();

    Locataires locataire(id.toStdString(), nom.toStdString(), date_debut.toStdString(),
                         date_fin.toStdString(), contact.toStdString(), activite.toStdString(), statut.toStdString());

    if (locataire.update_locataires()) {
        showNotification("Modification enregistrée avec succès!");
    } else {
        showNotification("Erreur lors de l'enregistrement de la modification!");
    }
}

void MainWindow::onPdfBtnClicked()
{
    QString fileName = "Exports/locataires.pdf";

    QPdfWriter pdf(fileName);
    pdf.setPageSize(QPageSize(QPageSize::A4));
    pdf.setResolution(300);

    QPainter painter(&pdf);

    QFont titleFont("Arial", 22, QFont::Bold);
    QFont headerFont("Arial", 12, QFont::Bold);
    QFont textFont("Arial", 11);

    painter.setFont(titleFont);
    painter.drawText(QRect(0, 0, pdf.width(), 100), Qt::AlignCenter, "🏠 Liste des Locataires");

    int topMargin = 130;
    int leftMargin = 50;
    int rowHeight = 40;
    int columnCount = ui->dataTable->columnCount() - 1;
    int columnWidth = (pdf.width() - 2 * leftMargin) / columnCount;

    painter.setFont(headerFont);
    painter.setBrush(QColor(200, 220, 255));
    painter.setPen(Qt::black);

    for (int col = 0; col < columnCount; ++col) {
        QRect headerRect(leftMargin + col * columnWidth, topMargin, columnWidth, rowHeight);
        painter.drawRect(headerRect);
        painter.drawText(headerRect, Qt::AlignCenter, ui->dataTable->horizontalHeaderItem(col)->text());
    }

    painter.setFont(textFont);
    int rowY = topMargin + rowHeight;

    for (int row = 0; row < ui->dataTable->rowCount(); ++row) {
        for (int col = 0; col < columnCount; ++col) {
            QRect cellRect(leftMargin + col * columnWidth, rowY, columnWidth, rowHeight);
            QTableWidgetItem *item = ui->dataTable->item(row, col);
            QString text = item ? item->text() : "";
            painter.drawRect(cellRect);
            painter.drawText(cellRect, Qt::AlignCenter, text);
        }
        rowY += rowHeight;
    }

    painter.end();

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("✅ Export PDF Réussi");
    msgBox.setIcon(QMessageBox::Information);

    msgBox.setStyleSheet(
        "QMessageBox {"
        "   background-color: #f8f9fa;"
        "   border: 1px solid #dee2e6;"
        "   border-radius: 8px;"
        "   font-family: 'Segoe UI', Arial, sans-serif;"
        "   min-width: 300px;"
        "}"
        "QMessageBox QLabel {"
        "   color: #212529;"
        "   font-size: 14px;"
        "   padding: 15px;"
        "}"
        "QMessageBox QPushButton {"
        "   background-color: #28a745;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 4px;"
        "   padding: 8px 16px;"
        "   min-width: 80px;"
        "   font-size: 13px;"
        "}"
        "QMessageBox QPushButton:hover {"
        "   background-color: #218838;"
        "}"
        "QMessageBox QPushButton:focus {"
        "   outline: none;"
        "   box-shadow: 0 0 0 2px rgba(40, 167, 69, 0.3);"
        "}"
        );

    QString message = QString(
                          "<div style='font-size:12pt; color:#222;'>"
                          "<p><b>📄 Export PDF réussi !</b></p>"
                          "<p><span style='color:#555;'>📁 Fichier enregistré :</span><br>"
                          "<code style='font-size:10pt; font-family:monospace; background:#f1f1f1; padding:2px 5px; border-radius:3px;'>%1</code></p>"
                          "<hr style='border:1px solid #ddd; margin:10px 0;'/>"
                          "<p style='color:#28a745;'>✔ Les données ont été exportées avec succès au format PDF.</p>"
                          "</div>"
                          ).arg(fileName);

    msgBox.setText(message);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}
// Export en Excel (CSV)
void MainWindow::onExcelBtnClicked()
{
    QString fileName = "Exports/locataires.csv";

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);

    for (int col = 0; col < ui->dataTable->columnCount()-1; ++col) {
        out << "\"" << ui->dataTable->horizontalHeaderItem(col)->text() << "\"";
        if (col < ui->dataTable->columnCount()-2)
            out << ",";
        else
            out << "\n";
    }

    for (int row = 0; row < ui->dataTable->rowCount(); ++row) {
        for (int col = 0; col < ui->dataTable->columnCount()-1; ++col) {
            QTableWidgetItem *item = ui->dataTable->item(row, col);
            out << "\"" << (item ? item->text() : "") << "\"";
            if (col < ui->dataTable->columnCount()-2)
                out << ",";
        }
        out << "\n";
    }

    file.close();

    QMessageBox msgBox;
    msgBox.setWindowTitle("✅ Exportation réussie");
    msgBox.setIcon(QMessageBox::Information);

    msgBox.setStyleSheet(
        "QMessageBox {"
        "   background-color: #f8f9fa;"
        "   border: 1px solid #dee2e6;"
        "   border-radius: 8px;"
        "   font-family: 'Segoe UI', Arial, sans-serif;"
        "   min-width: 300px;"
        "}"
        "QMessageBox QLabel {"
        "   color: #212529;"
        "   font-size: 14px;"
        "   padding: 15px;"
        "}"
        "QMessageBox QPushButton {"
        "   background-color: #28a745;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 4px;"
        "   padding: 8px 16px;"
        "   min-width: 80px;"
        "   font-size: 13px;"
        "}"
        "QMessageBox QPushButton:hover {"
        "   background-color: #218838;"
        "}"
        "QMessageBox QPushButton:focus {"
        "   outline: none;"
        "   box-shadow: 0 0 0 2px rgba(40, 167, 69, 0.3);"
        "}"
        );

    QString message = QString(
                          "<div style='font-size:12pt; color:#222;'>"
                          "<p><b>📊 Export Excel réussi !</b></p>"
                          "<p><span style='color:#555;'>📁 Fichier enregistré :</span><br>"
                          "<code style='font-size:10pt; font-family:monospace; background:#f1f1f1; padding:2px 5px; border-radius:3px;'>%1</code></p>"
                          "<hr style='border:1px solid #ddd; margin:10px 0;'/>"
                          "<p style='color:#28a745;'>✔ Les données ont été exportées avec succès au format CSV.</p>"
                          "</div>"
                          ).arg(fileName);

    msgBox.setText(message);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}
void MainWindow::onSearchTextChanged(const QString &text)
{
    for (int row = 0; row < ui->dataTable->rowCount(); ++row) {
        bool matchFound = false;
        for (int col = 0; col < ui->dataTable->columnCount(); ++col) {
            QTableWidgetItem *item = ui->dataTable->item(row, col);
            if (item && item->text().contains(text, Qt::CaseInsensitive)) {
                matchFound = true;
                break;
            }
        }
        ui->dataTable->setRowHidden(row, !matchFound);
    }
}

void MainWindow::onColumnHeaderClicked(int column)
{
    static bool ascending = true;
    ui->dataTable->sortByColumn(column, ascending ? Qt::AscendingOrder : Qt::DescendingOrder);
    ascending = !ascending;
}

void MainWindow::onSortButtonClicked()
{
    QMenu sortMenu(this);
    sortMenu.setStyleSheet(
        "QMenu {"
        "   background-color: white;"
        "   border: 1px solid #ddd;"
        "}"
        "QMenu::item {"
        "   padding: 5px 20px;"
        "}"
        "QMenu::item:selected {"
        "   background-color: #f0f0f0;"
        "}"
        );

    for (int col = 0; col < ui->dataTable->columnCount()-1; ++col) {
        QString header = ui->dataTable->horizontalHeaderItem(col)->text();
        QAction *action = sortMenu.addAction("Trier par " + header);
        connect(action, &QAction::triggered, [this, col]() {
            onColumnHeaderClicked(col);
        });
    }

    sortMenu.exec(ui->sortBtn->mapToGlobal(QPoint(0, ui->sortBtn->height())));
}

void MainWindow::onStatsBtnClicked()
{
    QDialog statsDialog(this);
    statsDialog.setWindowTitle("Statistiques des Locataires par Statut");
    statsDialog.resize(600, 600);

    QVBoxLayout *layout = new QVBoxLayout(&statsDialog);

    // Requête pour les statistiques par statut
    QSqlQuery statusQuery("SELECT STATUT, COUNT(*) FROM LOCATAIRES GROUP BY STATUT");
    QPieSeries *statusSeries = new QPieSeries();

    while (statusQuery.next()) {
        QString status = statusQuery.value(0).toString();
        int count = statusQuery.value(1).toInt();
        statusSeries->append(status + " (" + QString::number(count) + ")", count);
    }

    // Configuration du graphique
    QChart *statusChart = new QChart();
    statusChart->addSeries(statusSeries);
    statusChart->setTitle("Répartition des locataires par statut");
    statusChart->legend()->setVisible(true);
    statusChart->legend()->setAlignment(Qt::AlignRight);

    QChartView *statusChartView = new QChartView(statusChart);
    statusChartView->setRenderHint(QPainter::Antialiasing);

    layout->addWidget(statusChartView);
    statsDialog.exec();
}
void MainWindow::onBackBtnClicked()
{
    int currentIndex = ui->stackedWidget_3->currentIndex();
    if (currentIndex > 0) {
        ui->stackedWidget_3->setCurrentIndex(currentIndex - 1);
    }
}

void MainWindow::onPageChanged(int index)
{
    if (index == 1) { // Page des données
        onFetchDataTableBtnClicked();
    }
}

void MainWindow::setupSMSIntegration()
{
    // Suppression du bouton/menu SMS dans le champ contact

    // Conservez uniquement la partie pour les SMS automatiques (notifications automatiques)
    QDate today = QDate::currentDate();
    QDate warningDate = today.addDays(7);

    QSqlQuery query;
    query.prepare("SELECT nom, contact, date_fin FROM LOCATAIRES WHERE date_fin BETWEEN ? AND ?");
    query.addBindValue(today.toString("yyyy-MM-dd"));
    query.addBindValue(warningDate.toString("yyyy-MM-dd"));

    if (query.exec()) {
        while (query.next()) {
            QString nom = query.value(0).toString();
            QString contact = query.value(1).toString();
            QString dateFin = query.value(2).toString();

            QString message = QString("Cher %1, votre contrat expire le %2. Merci de contacter l'administration.")
                                  .arg(nom)
                                  .arg(dateFin);

            smsManager->sendSMS("+" + contact, message);
        }
    }
}
void MainWindow::showNotification(const QString &message, const QString &type)
{
    if (!ui->popupNotificationContainer) return;

    // Style dynamique amélioré avec effets modernes
    QString styleSheet = R"(
        #popupNotificationContainer {
            background-color: %1;
            color: white;
            border-radius: 12px;
            padding: 15px;
            border: none;
            box-shadow: 0 6px 16px rgba(0, 0, 0, 0.15);
        }
        #notificationMessage {
            color: white;
            font-size: 14px;
            font-weight: 500;
            padding: 5px;
            margin-left: 10px;
        }
        #closeNotificationBtn {
            background-color: transparent;
            border: none;
            border-radius: 8px;
            padding: 5px;
            qproperty-icon: url(:/Icon/src/x.svg);
            qproperty-iconSize: 16px;
        }
        #closeNotificationBtn:hover {
            background-color: rgba(255, 255, 255, 0.2);
        }
    )";

    // Couleurs selon le type avec dégradés
    QString color;
    QString iconPath;
    if (type == "success") {
        color = "qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 #28a745, stop:1 #5cb85c)";
        iconPath = ":/Icon/src/check-circle.svg";
    } else if (type == "error") {
        color = "qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 #dc3545, stop:1 #d9534f)";
        iconPath = ":/Icon/src/alert-circle.svg";
    } else if (type == "warning") {
        color = "qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 #ffc107, stop:1 #f0ad4e)";
        iconPath = ":/Icon/src/alert-triangle.svg";
    } else {
        color = "qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 #17a2b8, stop:1 #5bc0de)";
        iconPath = ":/Icon/src/info.svg";
    }

    // Appliquer le style
    ui->popupNotificationContainer->setStyleSheet(styleSheet.arg(color));

    // Ajouter une icône de type
    QLabel *iconLabel = new QLabel();
    iconLabel->setPixmap(QPixmap(iconPath).scaled(24, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    iconLabel->setStyleSheet("QLabel { margin-right: 10px; }");

    // Réorganiser le layout de la notification
    if (ui->popupNotificationContainer->layout()) {
        delete ui->popupNotificationContainer->layout();
    }

    QHBoxLayout *layout = new QHBoxLayout(ui->popupNotificationContainer);
    layout->addWidget(iconLabel);
    layout->addWidget(ui->notificationMessage);
    layout->addWidget(ui->closeNotificationBtn);
    layout->setContentsMargins(15, 15, 15, 15);
    layout->setSpacing(10);

    // Configuration du message
    ui->notificationMessage->setText(message);
    ui->popupNotificationContainer->setFixedSize(500, 80);
    ui->popupNotificationContainer->hide();
    ui->popupNotificationContainer->raise();

    // Animation d'entrée plus dynamique
    QPropertyAnimation *animation = new QPropertyAnimation(ui->popupNotificationContainer, "geometry");
    animation->setDuration(400);
    animation->setStartValue(QRect((width()-500)/2, -100, 500, 80));
    animation->setEndValue(QRect((width()-500)/2, 40, 500, 80));
    animation->setEasingCurve(QEasingCurve::OutBack);

    // Animation de tremblement pour les erreurs
    if (type == "error") {
        QSequentialAnimationGroup *shakeGroup = new QSequentialAnimationGroup(this);

        for (int i = 0; i < 3; ++i) {
            QPropertyAnimation *shake = new QPropertyAnimation(ui->popupNotificationContainer, "pos");
            shake->setDuration(50);
            shake->setStartValue(ui->popupNotificationContainer->pos());
            shake->setEndValue(ui->popupNotificationContainer->pos() + QPoint((i%2) ? 5 : -5, 0));
            shakeGroup->addAnimation(shake);
        }

        QPropertyAnimation *returnToPos = new QPropertyAnimation(ui->popupNotificationContainer, "pos");
        returnToPos->setDuration(50);
        returnToPos->setStartValue(ui->popupNotificationContainer->pos());
        returnToPos->setEndValue(QRect((width()-500)/2, 40, 500, 80).topLeft());
        shakeGroup->addAnimation(returnToPos);

        QSequentialAnimationGroup *group = new QSequentialAnimationGroup(this);
        group->addAnimation(animation);
        group->addAnimation(shakeGroup);
        group->start(QAbstractAnimation::DeleteWhenStopped);
    } else {
        animation->start(QAbstractAnimation::DeleteWhenStopped);
    }

    // Animation de sortie (fondu + translation)
    auto fadeOutNotification = [this]() {
        QParallelAnimationGroup *exitAnimations = new QParallelAnimationGroup(this);

        QPropertyAnimation *fadeOut = new QPropertyAnimation(ui->popupNotificationContainer, "windowOpacity");
        fadeOut->setDuration(500);
        fadeOut->setStartValue(1);
        fadeOut->setEndValue(0);

        QPropertyAnimation *moveUp = new QPropertyAnimation(ui->popupNotificationContainer, "pos");
        moveUp->setDuration(500);
        moveUp->setStartValue(ui->popupNotificationContainer->pos());
        moveUp->setEndValue(ui->popupNotificationContainer->pos() - QPoint(0, 20));

        exitAnimations->addAnimation(fadeOut);
        exitAnimations->addAnimation(moveUp);

        connect(exitAnimations, &QParallelAnimationGroup::finished, [this]() {
            if (ui->popupNotificationContainer) {
                ui->popupNotificationContainer->hide();
                ui->popupNotificationContainer->setWindowOpacity(1);
            }
        });

        exitAnimations->start(QAbstractAnimation::DeleteWhenStopped);
    };

    // Démarrer le timer pour la disparition
    QTimer::singleShot(3000, this, fadeOutNotification);

    // Afficher la notification
    ui->popupNotificationContainer->show();
}
void MainWindow::showSMSDialog(const QString &phone, const QString &message)
{
    QDialog dialog(this);
    dialog.setWindowTitle("Envoyer SMS");
    dialog.setStyleSheet(
        "QDialog {"
        "   background-color: #f8f9fa;"
        "   border: 1px solid #dee2e6;"
        "   border-radius: 8px;"
        "}"
        "QLabel {"
        "   color: #495057;"
        "   font-weight: bold;"
        "}"
        "QLineEdit, QTextEdit {"
        "   border: 1px solid #ced4da;"
        "   border-radius: 4px;"
        "   padding: 8px;"
        "   font-size: 14px;"
        "}"
        "QPushButton {"
        "   background-color: #28a745;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 4px;"
        "   padding: 8px 16px;"
        "   min-width: 80px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #218838;"
        "}"
        "QPushButton#cancelButton {"
        "   background-color: #6c757d;"
        "}"
        "QPushButton#cancelButton:hover {"
        "   background-color: #5a6268;"
        "}"
        );

    QVBoxLayout *layout = new QVBoxLayout(&dialog);

    QLabel *phoneLabel = new QLabel("Numéro de téléphone:");
    QLineEdit *phoneEdit = new QLineEdit(phone);
    phoneEdit->setReadOnly(true);

    QLabel *messageLabel = new QLabel("Message:");
    QTextEdit *messageEdit = new QTextEdit(message);

    QPushButton *sendButton = new QPushButton("Envoyer");
    QPushButton *cancelButton = new QPushButton("Annuler");
    cancelButton->setObjectName("cancelButton");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(sendButton);
    buttonLayout->addWidget(cancelButton);

    layout->addWidget(phoneLabel);
    layout->addWidget(phoneEdit);
    layout->addWidget(messageLabel);
    layout->addWidget(messageEdit);
    layout->addLayout(buttonLayout);

    connect(sendButton, &QPushButton::clicked, [&]() {
        smsManager->sendSMS(phoneEdit->text(), messageEdit->toPlainText());
        dialog.accept();

        // Notification de succès stylée
        showNotification("SMS envoyé avec succès à " + phoneEdit->text(), "success");
    });

    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

    dialog.exec();
}
double MainWindow::calculerMontantLoyer()
{
    QDate dateDebut = QDate::fromString(ui->date->text(), "yyyy-MM-dd");
    QDate dateFin = QDate::fromString(ui->date_fin->text(), "yyyy-MM-dd");

    if (!dateDebut.isValid() || !dateFin.isValid()) {
        return 0.0;
    }

    int jours = dateDebut.daysTo(dateFin);
    double tauxJournalier = 50.0; // Exemple: 50 DT par jour

    return jours * tauxJournalier;
}
void MainWindow::on_sendButton_clicked()
{
    // À compléter si besoin
}
 // Pour QUrl::fromLocalFile


void MainWindow::onSmsSent(bool success, const QString& message)
{
    if (success) {
        showNotification("SMS envoyé avec succès : " + message, "success");
    } else {
        showNotification("Échec de l'envoi du SMS : " + message, "error");
    }
}
// Ajoutez cette méthode dans MainWindow

// ...

/*void MainWindow::onAjoutAutoClicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Choisir une photo",
        QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),
        "Images (*.jpg *.jpeg *.png)"
        );
    if (fileName.isEmpty()) return;

    // Vérifie le format de l'image
    if (!fileName.endsWith(".jpg", Qt::CaseInsensitive) &&
        !fileName.endsWith(".jpeg", Qt::CaseInsensitive) &&
        !fileName.endsWith(".png", Qt::CaseInsensitive)) {
        showNotification("Format d'image non supporté. Utilisez JPG ou PNG.", "error");
        return;
    }

    // Redimensionne l'image si elle est trop grande (ex: > 2000px)
    QImage image(fileName);
    if (image.width() > 2000 || image.height() > 2000) {
        image = image.scaled(2000, 2000, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QString tempPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/ocr_resized.png";
        image.save(tempPath, "PNG");
        fileName = tempPath;
    }

    QString tesseractPath = "tesseract.exe";
    QString tessdataPath = "tessdata";
    QString outputFile = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/ocr_output";
    QStringList arguments;
    arguments << fileName << outputFile << "-l" << "fra" << "--psm" << "6" << "--tessdata-dir" << tessdataPath;

    QProcess process;
    process.start(tesseractPath, arguments);
    process.waitForFinished();

    QString stdErr = process.readAllStandardError();
    if (!stdErr.isEmpty()) {
        showNotification("Erreur Tesseract : " + stdErr, "error");
        return;
    }

    QFile ocrFile(outputFile + ".txt");
    if (!ocrFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        showNotification("Erreur lors de la lecture du résultat OCR", "error");
        return;
    }
    QString ocrText = ocrFile.readAll();
    ocrFile.close();

    // Affiche le texte OCR brut pour diagnostic
    QMessageBox::information(this, "Texte OCR brut", ocrText);

    // Nettoyage du texte OCR
    ocrText.replace('\r', "");
    ocrText.replace('\t', " ");
    ocrText.replace(QRegularExpression("[ ]{2,}"), " ");

    // Extraction robuste des champs
    QString nom, contact, activite;
    QRegularExpression contactRegex("\\b\\d{8}\\b");
    QStringList lines = ocrText.split('\n', Qt::SkipEmptyParts);

    // Recherche du contact sur toutes les lignes
    for (const QString& line : lines) {
        QRegularExpressionMatch match = contactRegex.match(line);
        if (match.hasMatch()) {
            contact = match.captured(0);
            break;
        }
    }

    // Extraction du nom et de l'activité (premières lignes non vides et différentes du contact)
    for (const QString& line : lines) {
        if (nom.isEmpty() && !line.contains(contact)) {
            nom = line.trimmed();
            continue;
        }
        if (!nom.isEmpty() && !line.contains(contact)) {
            activite = line.trimmed();
            break;
        }
    }

    ui->nom->setText(nom);
    ui->contact->setText(contact);
    ui->activite->setText(activite);

    showNotification("Import automatique terminé", "success");
}*/
void MainWindow::onAjoutAutoClicked()
{
    // 1. Sélection du fichier avec une interface plus professionnelle
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Sélectionner un document professionnel"),
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
        tr("Documents PDF (*.pdf);;Images (*.jpg *.jpeg *.png);;Tous les fichiers (*)")
        );

    if (fileName.isEmpty()) {
        return;
    }

    // 2. Conversion PDF en image avec gestion d'erreur améliorée
    QString imagePath = fileName;
    if (fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        QString pdftoppmPath = "pdftoppm.exe";

        // Vérification que l'exécutable existe
        if (!QFile::exists(pdftoppmPath)) {
            showNotification(tr("L'outil de conversion PDF n'a pas été trouvé."), "error");
            return;
        }

        QString tempImageBase = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/pdf_page";
        QProcess pdfProcess;

        // Paramètres améliorés pour la conversion PDF
        pdfProcess.start(pdftoppmPath, {
                                           "-png",
                                           "-singlefile",
                                           "-f", "1", "-l", "1",
                                           "-r", "300",  // Résolution à 300 DPI
                                           "-gray",      // Mode grayscale pour meilleur OCR
                                           fileName,
                                           tempImageBase
                                       });

        if (!pdfProcess.waitForFinished(20000)) { // Timeout de 20s
            showNotification(tr("La conversion PDF a pris trop de temps."), "error");
            return;
        }

        imagePath = tempImageBase + ".png";
        if (!QFile::exists(imagePath)) {
            showNotification(tr("Échec de la conversion PDF en image."), "error");
            return;
        }
    }

    // 3. Vérification et prétraitement de l'image
    QImage image(imagePath);
    if (image.isNull()) {
        showNotification(tr("Impossible de charger l'image."), "error");
        return;
    }

    // Redimensionnement intelligent avec maintien des proportions
    if (image.width() > 2000 || image.height() > 2000) {
        image = image.scaled(2000, 2000, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QString tempPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/ocr_resized.png";
        if (!image.save(tempPath, "PNG", 100)) { // Qualité à 100%
            showNotification(tr("Échec du redimensionnement de l'image."), "error");
            return;
        }
        imagePath = tempPath;
    }

    // 4. OCR avec Tesseract - configuration professionnelle
    QString tesseractPath = "tesseract.exe";
    if (!QFile::exists(tesseractPath)) {
        showNotification(tr("Moteur OCR non trouvé."), "error");
        return;
    }

    QString outputFile = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/ocr_output";
    QProcess ocrProcess;

    // Paramètres OCR optimisés
    ocrProcess.start(tesseractPath, {
                                        imagePath,
                                        outputFile,
                                        "-l", "fra+eng",      // Français + Anglais
                                        "--psm", "6",         // Mode "Bloc uniforme de texte"
                                        "--oem", "1",         // Moteur LSTM seulement
                                        "-c", "preserve_interword_spaces=1"
                                    });

    if (!ocrProcess.waitForFinished(20000)) { // Timeout de 20s
        showNotification(tr("L'analyse OCR a pris trop de temps."), "error");
        return;
    }

    // 5. Lecture du résultat OCR avec gestion d'erreur
    QFile ocrResult(outputFile + ".txt");
    if (!ocrResult.open(QIODevice::ReadOnly | QIODevice::Text)) {
        showNotification(tr("Impossible de lire le résultat OCR."), "error");
        return;
    }

    QString ocrText = ocrResult.readAll().trimmed();
    ocrResult.close();

    if (ocrText.isEmpty()) {
        showNotification(tr("Aucun texte détecté dans le document."), "warning");
        return;
    }

    // 6. Extraction des champs avec expressions régulières améliorées
    QMap<QString, QString> champsTrouves;
    QStringList lines = ocrText.split('\n', Qt::SkipEmptyParts);

    // Patterns améliorés pour documents professionnels
    QRegularExpression nomRegex(
        "^(?:NOM|NAME|NOM\\s*D[U'É]\\s*FAMILLE)\\s*[:\\-\\s]+([^\\n]+)$",
        QRegularExpression::CaseInsensitiveOption);

    QRegularExpression activiteRegex(
        "^(?:ACTIVIT[ÉE]|FONCTION|POSTE|PROFESSION)\\s*[:\\-\\s]+([^\\n]+)$",
        QRegularExpression::CaseInsensitiveOption);

    QRegularExpression statutRegex(
        "^(?:STATUT|POSITION|GRADE|NIVEAU)\\s*[:\\-\\s]+([^\\n]+)$",
        QRegularExpression::CaseInsensitiveOption);

    // Recherche dans toutes les lignes
    for (const QString &line : lines) {
        QString trimmedLine = line.trimmed();

        if (ui->nom && champsTrouves.value("Nom").isEmpty()) {
            QRegularExpressionMatch match = nomRegex.match(trimmedLine);
            if (match.hasMatch()) {
                champsTrouves["Nom"] = match.captured(1).trimmed();
                continue;
            }
        }

        if (ui->activite && champsTrouves.value("Activité").isEmpty()) {
            QRegularExpressionMatch match = activiteRegex.match(trimmedLine);
            if (match.hasMatch()) {
                champsTrouves["Activité"] = match.captured(1).trimmed();
                continue;
            }
        }

        if (ui->statut && champsTrouves.value("Statut").isEmpty()) {
            QRegularExpressionMatch match = statutRegex.match(trimmedLine);
            if (match.hasMatch()) {
                champsTrouves["Statut"] = match.captured(1).trimmed();
                continue;
            }
        }
    }

    // Fallback intelligent pour documents non structurés
    if (ui->nom && champsTrouves.value("Nom").isEmpty() && !lines.isEmpty()) {
        // Prend la première ligne qui ressemble à un nom (majuscules, plusieurs mots)
        QString firstLine = lines.first().trimmed();
        if (firstLine.split(' ', Qt::SkipEmptyParts).size() >= 2) {
            champsTrouves["Nom"] = firstLine;
        }
    }

    if (ui->activite && champsTrouves.value("Activité").isEmpty() && lines.size() > 1) {
        // Cherche des mots-clés professionnels
        QStringList keywords = {"Ingénieur", "Manager", "Technicien", "Consultant"};
        for (const QString& line : lines) {
            for (const QString& kw : keywords) {
                if (line.contains(kw, Qt::CaseInsensitive)) {
                    champsTrouves["Activité"] = line.trimmed();
                    break;
                }
            }
            if (!champsTrouves.value("Activité").isEmpty()) break;
        }
    }

    if (ui->statut && champsTrouves.value("Statut").isEmpty() && lines.size() > 2) {
        champsTrouves["Statut"] = lines[2].trimmed();
    }

    // 7. Fenêtre de confirmation améliorée
    if (!champsTrouves.isEmpty()) {
        QDialog confirmationDialog(this);
        confirmationDialog.setWindowTitle(tr("Vérification des données"));
        confirmationDialog.setMinimumWidth(500);

        // Style professionnel
        confirmationDialog.setStyleSheet(R"(
            QDialog {
                background: #f8f9fa;
                font-family: 'Segoe UI', Arial;
            }
            QLabel {
                font-size: 12px;
                color: #495057;
                font-weight: bold;
            }
            QLineEdit {
                padding: 8px;
                border: 1px solid #ced4da;
                border-radius: 4px;
                font-size: 14px;
                min-width: 300px;
            }
            QPushButton {
                background-color: #007bff;
                color: white;
                border: none;
                padding: 10px 15px;
                font-size: 14px;
                border-radius: 4px;
                min-width: 120px;
            }
            QPushButton:hover {
                background-color: #0069d9;
            }
        )");

        QFormLayout *layout = new QFormLayout(&confirmationDialog);
        QMap<QString, QLineEdit*> edits;

        // Ajout des champs avec labels professionnels
        if (champsTrouves.contains("Nom")) {
            QLineEdit *edit = new QLineEdit(champsTrouves["Nom"]);
            layout->addRow(tr("Nom complet:"), edit);
            edits["Nom"] = edit;
        }

        if (champsTrouves.contains("Activité")) {
            QLineEdit *edit = new QLineEdit(champsTrouves["Activité"]);
            layout->addRow(tr("Fonction/Poste:"), edit);
            edits["Activité"] = edit;
        }

        if (champsTrouves.contains("Statut")) {
            QLineEdit *edit = new QLineEdit(champsTrouves["Statut"]);
            layout->addRow(tr("Statut/Grade:"), edit);
            edits["Statut"] = edit;
        }

        QPushButton *validerBtn = new QPushButton(tr("Valider"));
        layout->addRow(validerBtn);

        connect(validerBtn, &QPushButton::clicked, [&]() {
            if (ui->nom && edits.contains("Nom"))
                ui->nom->setText(edits["Nom"]->text());
            if (ui->activite && edits.contains("Activité"))
                ui->activite->setText(edits["Activité"]->text());
            if (ui->statut && edits.contains("Statut"))
                ui->statut->setText(edits["Statut"]->text());

            confirmationDialog.accept();
            showNotification(tr("Données importées avec succès"), "success");
        });

        confirmationDialog.exec();
    } else {
        showNotification(tr("Aucune donnée professionnelle reconnue"), "warning");
    }
}// Implémentation des fonctions helper
QString MainWindow::convertPdfToImageIfNeeded(const QString &fileName)
{
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive))
        return fileName;

    // Chemin exact spécifié avec vérification des barres obliques
    QString pdftoppmPath = "pdftoppm.exe";

    // Vérification que l'exécutable existe
    if (!QFile::exists(pdftoppmPath)) {
        showNotification("pdftoppm.exe introuvable à l'emplacement :\n" + pdftoppmPath, "error");
        return "";
    }

    QString tempImageBase = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/pdf_page";
    QStringList arguments = {
        "-png",
        "-singlefile",
        "-f", "1",  // Première page seulement
        "-l", "1",
        fileName,
        tempImageBase
    };

    QProcess pdfProcess;
    pdfProcess.setProcessChannelMode(QProcess::MergedChannels);
    pdfProcess.start(pdftoppmPath, arguments);

    // Attente avec timeout de 20 secondes
    if (!pdfProcess.waitForFinished(20000)) {
        if (pdfProcess.state() == QProcess::Running) {
            pdfProcess.kill();
            pdfProcess.waitForFinished();
        }
        showNotification("Timeout lors de la conversion PDF. Le fichier peut être trop complexe ou corrompu.", "error");
        return "";
    }

    // Vérification du résultat
    QString imagePath = tempImageBase + ".png";
    if (!QFile::exists(imagePath)) {
        QString errorOutput = pdfProcess.readAllStandardError();
        if (errorOutput.isEmpty()) errorOutput = "Aucun message d'erreur disponible";

        showNotification("Échec de la conversion PDF :\n" + errorOutput, "error");
        return "";
    }

    return imagePath;
}
QString MainWindow::performOCR(const QString &imagePath)
{
    QImage image(imagePath);
    if (image.width() > 2000 || image.height() > 2000) {
        image = image.scaled(2000, 2000, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QString tempPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/ocr_resized.png";
        if (!image.save(tempPath, "PNG")) {
            showNotification("Erreur lors du redimensionnement", "error");
            return "";
        }
    }

    QString tesseractPath = "tesseract.exe";
    QString outputFile = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/ocr_output";

    QProcess process;
    process.start(tesseractPath, {
                                     imagePath, outputFile,
                                     "-l", "fra+eng",
                                     "--psm", "6",
                                     "--oem", "1"
                                 });

    if (!process.waitForFinished(10000)) {
        showNotification("Timeout lors de l'OCR", "error");
        return "";
    }

    QFile ocrFile(outputFile + ".txt");
    if (!ocrFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        showNotification("Impossible de lire le résultat OCR", "error");
        return "";
    }

    QString text = ocrFile.readAll();
    ocrFile.close();

    return text.simplified();
}

QMap<QString, QString> MainWindow::extractProfessionalData(const QString &text)
{
    QMap<QString, QString> data;
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);

    QRegularExpression nomRegex("NOM\\s*[:\\-]\\s*(.+)$", QRegularExpression::CaseInsensitiveOption);
    QRegularExpression activiteRegex("(ACTIVITÉ|ACTIVITE|FONCTION|ROLE)\\s*[:\\-]\\s*(.+)$", QRegularExpression::CaseInsensitiveOption);
    QRegularExpression statutRegex("(STATUT|POSITION|GRADE)\\s*[:\\-]\\s*(.+)$", QRegularExpression::CaseInsensitiveOption);

    for (const QString &line : lines) {
        QString trimmedLine = line.trimmed();

        if (data.value("nom").isEmpty()) {
            QRegularExpressionMatch nomMatch = nomRegex.match(trimmedLine);
            if (nomMatch.hasMatch()) {
                data["nom"] = nomMatch.captured(1).trimmed();
                continue;
            }
        }

        if (data.value("activite").isEmpty()) {
            QRegularExpressionMatch activiteMatch = activiteRegex.match(trimmedLine);
            if (activiteMatch.hasMatch()) {
                data["activite"] = activiteMatch.captured(1).trimmed();
                continue;
            }
        }

        if (data.value("statut").isEmpty()) {
            QRegularExpressionMatch statutMatch = statutRegex.match(trimmedLine);
            if (statutMatch.hasMatch()) {
                data["statut"] = statutMatch.captured(1).trimmed();
                continue;
            }
        }
    }

    // Fallback pour les fichiers sans format standard
    if (data.value("nom").isEmpty() && !lines.isEmpty()) {
        data["nom"] = lines.first().trimmed();
    }
    if (data.value("activite").isEmpty() && lines.size() > 1) {
        data["activite"] = lines[1].trimmed();
    }
    if (data.value("statut").isEmpty() && lines.size() > 2) {
        data["statut"] = lines[2].trimmed();
    }

    return data;
}

void MainWindow::showConfirmationDialog(const QMap<QString, QString> &data)
{
    QDialog dialog(this);
    dialog.setWindowTitle("Vérification des informations");
    dialog.setMinimumWidth(400);

    QFormLayout *layout = new QFormLayout(&dialog);

    dialog.setStyleSheet(R"(
        QDialog { background: #f5f5f5; }
        QLabel { font-weight: bold; color: #333; }
        QLineEdit {
            padding: 8px;
            border: 1px solid #ddd;
            border-radius: 4px;
            min-width: 250px;
        }
        QPushButton {
            background-color: #4CAF50;
            color: white;
            border: none;
            padding: 10px 15px;
            border-radius: 4px;
        }
        QPushButton:hover { background-color: #45a049; }
    )");

    QLineEdit *nomEdit = new QLineEdit(data.value("nom", ""));
    QLineEdit *activiteEdit = new QLineEdit(data.value("activite", ""));
    QLineEdit *statutEdit = new QLineEdit(data.value("statut", ""));

    layout->addRow("Nom:", nomEdit);
    layout->addRow("Activité/Fonction:", activiteEdit);
    layout->addRow("Statut:", statutEdit);

    QPushButton *validerBtn = new QPushButton("Valider");
    layout->addRow(validerBtn);

    connect(validerBtn, &QPushButton::clicked, [&]() {
        if (ui->nom) ui->nom->setText(nomEdit->text());
        if (ui->activite) ui->activite->setText(activiteEdit->text());
        if (ui->statut) ui->statut->setText(statutEdit->text());

        dialog.accept();
        showNotification("Informations importées avec succès", "success");
    });

    dialog.exec();
}
void MainWindow::onSmsButtonClicked()
{
    // Créer la boîte de dialogue
    QDialog dialog(this);
    dialog.setWindowTitle("Envoyer SMS par ID");
    dialog.setFixedSize(520, 600); // hauteur augmentée
    dialog.setStyleSheet(
        "QDialog { background-color: #f8f9fa; border-radius: 10px; font-family: 'Segoe UI', Arial; }"
        "QLabel { font-size: 15px; color: #333; font-weight: bold; padding: 5px 0; }"
        "QLineEdit, QTextEdit, QComboBox, QDateEdit {"
        "    font-size: 14px; padding: 8px;"
        "    border: 1px solid #ccc;"
        "    border-radius: 6px;"
        "    background-color: white;"
        "} "
        "QTextEdit { min-height: 100px; }"
        "QComboBox::drop-down {"
        "    subcontrol-origin: padding;"
        "    subcontrol-position: top right;"
        "    width: 30px;"
        "    border-left: 1px solid #ccc;"
        "    background: #f0f0f0;"
        "    border-top-right-radius: 6px;"
        "    border-bottom-right-radius: 6px;"
        "} "
        "QComboBox QAbstractItemView {"
        "    background: white;"
        "    selection-background-color: #007bff;"
        "    selection-color: white;"
        "    border: 1px solid #aaa;"
        "    font-size: 14px;"
        "} "
        "QPushButton {"
        "    background-color: #28a745;"
        "    color: white;"
        "    border: none;"
        "    padding: 10px 20px;"
        "    border-radius: 6px;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "    margin-top: 15px;"
        "} "
        "QPushButton:hover { background-color: #218838; }"
        "QCalendarWidget {"
        "    background-color: white;"
        "    border: 1px solid #ccc;"
        "    border-radius: 10px;"
        "    font-size: 14px;"
        "} "
        "QCalendarWidget QToolButton {"
        "    background-color: #007bff;"
        "    color: white;"
        "    border: none;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "    height: 30px;"
        "} "
        "QCalendarWidget QMenu {"
        "    background-color: white;"
        "    border: 1px solid #ccc;"
        "} "
        "QCalendarWidget QSpinBox {"
        "    background-color: white;"
        "    font-size: 14px;"
        "} "
        "QCalendarWidget QAbstractItemView:enabled {"
        "    font-size: 14px;"
        "    color: black;"
        "    background-color: white;"
        "    selection-background-color: #007bff;"
        "    selection-color: white;"
        "} "
        );

    // Scroll area pour faire glisser si besoin
    QScrollArea *scrollArea = new QScrollArea(&dialog);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget *container = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(container);
    layout->setSpacing(10);
    layout->setContentsMargins(15, 15, 15, 15);

    scrollArea->setWidget(container);

    QVBoxLayout *dialogLayout = new QVBoxLayout(&dialog);
    dialogLayout->addWidget(scrollArea);

    // Champs
    QLabel *idLabel = new QLabel("ID du locataire:");
    QLineEdit *idLineEdit = new QLineEdit();
    idLineEdit->setValidator(new QIntValidator(1, 999999, this));

    QLabel *typeLabel = new QLabel("Type de message:");
    QComboBox *typeCombo = new QComboBox();
    typeCombo->addItem("Message personnalisé", "custom");
    typeCombo->addItem("Rappel de paiement", "payment");
    typeCombo->addItem("Alerte contrat", "contract");

    QLabel *amountLabel = new QLabel("Montant (DT):");
    QLineEdit *amountEdit = new QLineEdit();
    amountEdit->setValidator(new QDoubleValidator(0, 999999, 2, this));
    amountEdit->setVisible(false);

    QLabel *dateLabel = new QLabel("Date limite:");
    QDateEdit *dateEdit = new QDateEdit(QDate::currentDate());
    dateEdit->setDisplayFormat("dd/MM/yyyy");
    dateEdit->setCalendarPopup(true);
    dateEdit->setVisible(false);

    QLabel *messageLabel = new QLabel("Message:");
    QTextEdit *messageEdit = new QTextEdit();
    messageEdit->setPlaceholderText("Le message sera généré automatiquement selon le type sélectionné...");

    QPushButton *sendButton = new QPushButton("Envoyer SMS");

    // Ajout des widgets
    layout->addWidget(idLabel);
    layout->addWidget(idLineEdit);
    layout->addWidget(typeLabel);
    layout->addWidget(typeCombo);
    layout->addWidget(amountLabel);
    layout->addWidget(amountEdit);
    layout->addWidget(dateLabel);
    layout->addWidget(dateEdit);
    layout->addWidget(messageLabel);
    layout->addWidget(messageEdit);
    layout->addWidget(sendButton);

    // Variables locataire
    QString currentNom;
    QString currentContact;

    // Fonction pour mettre à jour le message automatiquement
    auto updateMessage = [&]() {
        QString type = typeCombo->currentData().toString();
        if (currentNom.isEmpty() || currentContact.isEmpty()) return;

        if (type == "payment") {
            double amount = amountEdit->text().toDouble();
            QDate dueDate = dateEdit->date();
            messageEdit->setPlainText(smsManager->generatePaymentReminder(currentNom, dueDate, amount));
        }
        else if (type == "contract") {
            QDate endDate = dateEdit->date();
            messageEdit->setPlainText(smsManager->generateContractAlert(currentNom, endDate));
        }
    };

    // Gestion visibilité champs
    connect(typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), [=](int){
        QString type = typeCombo->currentData().toString();
        amountEdit->setVisible(type == "payment");
        amountLabel->setVisible(type == "payment");
        dateEdit->setVisible(type != "custom");
        dateLabel->setVisible(type != "custom");

        if (type == "custom") {
            messageEdit->setReadOnly(false);
            messageEdit->clear();
            messageEdit->setPlaceholderText("Tapez votre message personnalisé ici...");
        } else {
            messageEdit->setReadOnly(true);
            updateMessage();
        }
    });

    // Mise à jour info locataire selon ID
    connect(idLineEdit, &QLineEdit::textChanged, [&](const QString &text) {
        if (text.isEmpty()) {
            currentNom.clear();
            currentContact.clear();
            return;
        }
        for (int row = 0; row < ui->dataTable->rowCount(); ++row) {
            QTableWidgetItem *idItem = ui->dataTable->item(row, 0);
            if (idItem && idItem->text() == text) {
                currentNom = ui->dataTable->item(row, 1)->text();
                currentContact = ui->dataTable->item(row, 4)->text();

                // Format numéro
                if (currentContact.length() == 8) {
                    currentContact = "+216" + currentContact;
                } else if (currentContact.startsWith("216") && currentContact.length() == 11) {
                    currentContact = "+" + currentContact;
                }

                updateMessage();
                break;
            }
        }
    });

    connect(amountEdit, &QLineEdit::textChanged, [&]() { updateMessage(); });
    connect(dateEdit, &QDateEdit::dateChanged, [&]() { updateMessage(); });

    // Envoi SMS
    connect(sendButton, &QPushButton::clicked, [&]() {
        if (idLineEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Erreur", "Veuillez entrer un ID valide");
            return;
        }
        if (currentNom.isEmpty() || currentContact.isEmpty()) {
            QMessageBox::warning(this, "Erreur", "Aucun locataire trouvé avec cet ID");
            return;
        }
        QString message = messageEdit->toPlainText().trimmed();
        if (message.isEmpty()) {
            QMessageBox::warning(this, "Erreur", "Le message ne peut pas être vide");
            return;
        }

        // Envoyer le SMS
        smsManager->sendSMS(currentContact, message);

        // Personnalisation de la fenêtre de succès
        QMessageBox msgBox;
        msgBox.setWindowTitle("Succès");
        msgBox.setIcon(QMessageBox::Information);

        // Personnalisation du texte avec un style HTML
        msgBox.setText(QString(
                           "<div style='font-size:16px; color:#333; font-weight:bold;'>"
                           "<p><span style='color:#28a745;'>SMS envoyé avec succès !</span></p>"
                           "<p><b>Destinataire:</b> %1 (%2)</p>"
                           "<p><b>Type:</b> %3</p>"
                           "<hr style='margin:10px 0; border:1px solid #28a745;'>"
                           "<p><b>Message:</b></p>"
                           "<div style='background:#f8f9fa; padding:10px; border-radius:4px; font-size:14px;'>"
                           "%4"
                           "</div>"
                           "</div>").arg(currentNom, currentContact, typeCombo->currentText(), message)
                       );

        // Appliquer un fond de couleur pour la boîte de dialogue
        msgBox.setStyleSheet(
            "QMessageBox {"
            "    background-color: #f4fdf2;"
            "    font-family: 'Segoe UI', Arial;"
            "}"
            "QMessageBox QLabel {"
            "    font-size: 14px;"
            "    color: #333;"
            "}"
            "QMessageBox QPushButton {"
            "    background-color: #28a745;"
            "    color: white;"
            "    border-radius: 5px;"
            "    padding: 10px 20px;"
            "    font-size: 14px;"
            "}"
            "QMessageBox QPushButton:hover {"
            "    background-color: #218838;"
            "}"
            );

        // Afficher la boîte de message
        msgBox.exec();

        // Fermer la fenêtre de la boîte de dialogue après le succès
        dialog.accept();
    });

    dialog.exec();
}



/**************************************** triki *****************************************/
void MainWindow::onresetFormClickedtriki(){
    ui->montant_transaction_2triki->clear();
    ui->type_transaction_2triki->clear();
    ui->description_transaction_2triki->clear();
    ui->categorie_transaction_2triki->clear();
    ui->mode_paiement_transaction_2triki->clear();
    QDate defaultDate(2025, 1, 1);
    ui->date_transaction_2triki->setDate(defaultDate);


}
// onCurrentRadioClicked slot to set the current date in QDateEdit
void MainWindow::onCurrentRadioClickedtriki() {
    if (ui->current_2triki->isChecked()) {  // Check if radio button is checked
        QDate date = QDate::currentDate();  // Get current date
        ui->date_transaction_2triki->setDate(date);  // Set date in QDateTimeEdit
    } else {
        QDate defaultDateTime(QDate(2025, 1, 1));
        ui->date_transaction_2triki->setDate(defaultDateTime);  // Clear the date
    }
}

void MainWindow::populateTransactionComboBoxtriki() {
    QSqlQuery query;
    query.prepare("SELECT IDTRANSACTION FROM TRANSACTION"); // Adjust table/column names as needed

    if (query.exec()) {
        ui->transactionComboBox_2triki->clear(); // Clear existing items in the combo box
        while (query.next()) {
            QString idTransaction = query.value(0).toString(); // Get the IDTRANSACTION value
            ui->transactionComboBox_2triki->addItem(idTransaction);   // Add it to the combo box
        }
    } else {
        qDebug() << "Error fetching IDTRANSACTION:" << query.lastError().text();
    }
}

void MainWindow::onSubmitFormClickedtriki() {
    // extract data from form
    QDate date = ui->date_transaction_2triki->date();
    float montant = ui->montant_transaction_2triki->text().toFloat();
    QString type = ui->type_transaction_2triki->text();
    QString description = ui->description_transaction_2triki->text();
    QString categorie = ui->categorie_transaction_2triki->text();
    QString mode_paiement = ui->mode_paiement_transaction_2triki->text();



    // Nettoyage des espaces superflus
    //date = date.trimmed();
    type = type.trimmed();
    description = description.trimmed();
    categorie = categorie.trimmed();
    mode_paiement = mode_paiement.trimmed();

    // Vérification des champs vides
    if (!date.isValid()) {
        showNotification("❌ Date is required and must be valid.");
        return;
    }
    if (montant <= 0) {
        showNotification("❌ Amount must be greater than 0.");
        return;
    }
    if (type.isEmpty()) {
        showNotification("❌ Transaction type is required.");
        return;
    }
    if (description.isEmpty()) {
        showNotification("❌ Description is required.");
        return;
    }
    if (categorie.isEmpty()) {
        showNotification("❌ Category is required.");
        return;
    }
    if (mode_paiement.isEmpty()) {
        showNotification("❌ Payment mode is required.");
        return;
    }
    /*
    // Vérification du format de la date (YYYY-MM-DD)
    QRegularExpression dateRegex(R"(^\d{4}-\d{2}-\d{2}$)");
    if (!dateRegex.match(date).hasMatch()) {
        showNotification("❌ Invalid date format. Use YYYY-MM-DD.");
        return;
    }

    // Vérification de la validité réelle de la date
    QDate parsedDate = QDate::fromString(date, "yyyy-MM-dd");
    if (!parsedDate.isValid()) {
        showNotification("❌ Invalid date. Please enter a correct calendar date.");
        return;
    }*/

    // Convert QDate to string in "yyyy-MM-dd" format
    QString dateString = date.toString("yyyy-MM-dd");
    //afficha dans qcombox




    Transaction transaction(0, dateString.toStdString(), montant, type.toStdString(), description.toStdString(), categorie.toStdString(), mode_paiement.toStdString());

    showNotification(transaction.ajouter_transaction() ? "Transaction added successfully!" : "Error adding transaction"), onresetFormClickedtriki();


}

// Fetch and display data in QTableWidget from database
void MainWindow::onfetchDataTableBtnClickedtriki() {
    Transaction t;
    QSqlQuery query = t.afficher_transaction();
    // qdebug query
    ui->dataTabletriki->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    int nb_rows = ui->nb->currentText().toInt();

    ui->dataTabletriki->setRowCount(0);

    for(int row = 0; query.next() && row<nb_rows ; row++) {
        // Fill row with query data
        ui->dataTabletriki->insertRow(row);
        ui->dataTabletriki->setItem(row, 0, new QTableWidgetItem(query.value(0).toString())); // ID ok
        ui->dataTabletriki->setItem(row, 1, new QTableWidgetItem(query.value(1).toString())); // Date
        ui->dataTabletriki->setItem(row, 2, new QTableWidgetItem(query.value(2).toString())); // Montant
        ui->dataTabletriki->setItem(row, 4, new QTableWidgetItem(query.value(3).toString())); // Description
        ui->dataTabletriki->setItem(row, 3, new QTableWidgetItem(query.value(4).toString())); // Type
        ui->dataTabletriki->setItem(row, 6, new QTableWidgetItem(query.value(5).toString())); //  Mode de paiement
        ui->dataTabletriki->setItem(row, 5, new QTableWidgetItem(query.value(6).toString())); // Catégorie
        // Add buttons
        auto updateBtn = new QPushButton("Update");
        auto deleteBtn = new QPushButton("Delete");
        ui->dataTabletriki->setCellWidget(row, 7, updateBtn);
        ui->dataTabletriki->setCellWidget(row, 8, deleteBtn);

        // Delete connection
        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {
            Transaction t;
            QString id = ui->dataTabletriki->item(row, 0)->text();  // Use the updated row index

            //ui->dataTable->removeRow(rowToDelete);
            showNotification(t.delete_transaction(id.toInt()) ? "Transaction deleted successfully!" : "Error deleting transaction");
            onfetchDataTableBtnClickedtriki();
        });



        // Update connection
        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            QString id = ui->dataTabletriki->item(row, 0)->text();
            qDebug() << "id to be updated:" << id;

            // Extraction de la date en tant que QString
            QString dateStr = ui->dataTabletriki->item(row, 1)->text().split('T')[0];
            qDebug() << "date:" << dateStr;

            // Création de l'objet Transaction avec la date en tant que string
            Transaction t(
                id.toInt(), // ID
                dateStr.toStdString(), // Date
                ui->dataTabletriki->item(row, 2)->text().toFloat(), // Montant (correct column)
                ui->dataTabletriki->item(row, 3)->text().toStdString(), // Type (correct column)
                ui->dataTabletriki->item(row, 4)->text().toStdString(), // Description
                ui->dataTabletriki->item(row, 5)->text().toStdString(), // Catégorie
                ui->dataTabletriki->item(row, 6)->text().toStdString() // Mode de paiement
                );

            // Affichage d'une notification en fonction du succès de la mise à jour
            showNotification(t.update_transaction() ? "Transaction updated successfully!" : "Error updating transaction");
            onfetchDataTableBtnClickedtriki();
        });
    }
}

void MainWindow::onfetchDataTableSearchBtnClickedtriki(){
    Transaction t;
    QSqlQuery query = t.rechercher_transaction(ui->search_linetriki->text().toInt()); // Rechercher une transaction par ID

    // qdebug query
    ui->dataTabletriki->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    int nb_rows = ui->nb->currentText().toInt();

    ui->dataTabletriki->setRowCount(0);

    for(int row = 0; query.next() && row<nb_rows ; row++) {
        // Fill row with query data
        ui->dataTabletriki->insertRow(row);
        ui->dataTabletriki->setItem(row, 0, new QTableWidgetItem(query.value(0).toString())); // ID ok
        ui->dataTabletriki->setItem(row, 1, new QTableWidgetItem(query.value(1).toString())); // Date
        ui->dataTabletriki->setItem(row, 2, new QTableWidgetItem(query.value(2).toString())); // Montant
        ui->dataTabletriki->setItem(row, 4, new QTableWidgetItem(query.value(3).toString())); // Description
        ui->dataTabletriki->setItem(row, 3, new QTableWidgetItem(query.value(4).toString())); // Type
        ui->dataTabletriki->setItem(row, 6, new QTableWidgetItem(query.value(5).toString())); //  Mode de paiement
        ui->dataTabletriki->setItem(row, 5, new QTableWidgetItem(query.value(6).toString())); // Catégorie
        // Add buttons
        auto updateBtn = new QPushButton("Update");
        auto deleteBtn = new QPushButton("Delete");
        ui->dataTabletriki->setCellWidget(row, 7, updateBtn);
        ui->dataTabletriki->setCellWidget(row, 8, deleteBtn);

        // Delete connection
        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {
            Transaction t;
            QString id = ui->dataTabletriki->item(row, 0)->text();  // Use the updated row index

            //ui->dataTable->removeRow(rowToDelete);
            showNotification(t.delete_transaction(id.toInt()) ? "Transaction deleted successfully!" : "Error deleting transaction");
            onfetchDataTableBtnClickedtriki();
        });



        // Update connection
        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            QString id = ui->dataTabletriki->item(row, 0)->text();
            qDebug() << "id to be updated:" << id;

            // Extraction de la date en tant que QString
            QString dateStr = ui->dataTabletriki->item(row, 1)->text().split('T')[0];
            qDebug() << "date:" << dateStr;

            // Création de l'objet Transaction avec la date en tant que string
            Transaction t(
                id.toInt(), // ID
                dateStr.toStdString(), // Date
                ui->dataTabletriki->item(row, 2)->text().toFloat(), // Montant (correct column)
                ui->dataTabletriki->item(row, 3)->text().toStdString(), // Type (correct column)
                ui->dataTabletriki->item(row, 4)->text().toStdString(), // Description
                ui->dataTabletriki->item(row, 5)->text().toStdString(), // Catégorie
                ui->dataTabletriki->item(row, 6)->text().toStdString() // Mode de paiement
                );

            // Affichage d'une notification en fonction du succès de la mise à jour
            showNotification(t.update_transaction() ? "Transaction updated successfully!" : "Error updating transaction");
            onfetchDataTableBtnClickedtriki();
        });
    }}

void MainWindow::onfetchDataTableSortBtnClickedtriki(){
    Transaction t;
    QSqlQuery query = t.afficher_transaction_trie(ui->tri_combobox->currentText()); // Rechercher une transaction par ID


    // qdebug query
    ui->dataTabletriki->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    int nb_rows = ui->nb->currentText().toInt();

    ui->dataTabletriki->setRowCount(0);

    for(int row = 0; query.next() && row<nb_rows ; row++) {
        // Fill row with query data
        ui->dataTabletriki->insertRow(row);
        ui->dataTabletriki->setItem(row, 0, new QTableWidgetItem(query.value(0).toString())); // ID ok
        ui->dataTabletriki->setItem(row, 1, new QTableWidgetItem(query.value(1).toString())); // Date
        ui->dataTabletriki->setItem(row, 2, new QTableWidgetItem(query.value(2).toString())); // Montant
        ui->dataTabletriki->setItem(row, 4, new QTableWidgetItem(query.value(3).toString())); // Description
        ui->dataTabletriki->setItem(row, 3, new QTableWidgetItem(query.value(4).toString())); // Type
        ui->dataTabletriki->setItem(row, 6, new QTableWidgetItem(query.value(5).toString())); //  Mode de paiement
        ui->dataTabletriki->setItem(row, 5, new QTableWidgetItem(query.value(6).toString())); // Catégorie
        // Add buttons
        auto updateBtn = new QPushButton("Update");
        auto deleteBtn = new QPushButton("Delete");
        ui->dataTabletriki->setCellWidget(row, 7, updateBtn);
        ui->dataTabletriki->setCellWidget(row, 8, deleteBtn);

        // Delete connection
        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {
            Transaction t;
            QString id = ui->dataTabletriki->item(row, 0)->text();  // Use the updated row index

            //ui->dataTable->removeRow(rowToDelete);
            showNotification(t.delete_transaction(id.toInt()) ? "Transaction deleted successfully!" : "Error deleting transaction");
            onfetchDataTableBtnClickedtriki();
        });



        // Update connection
        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            QString id = ui->dataTabletriki->item(row, 0)->text();
            qDebug() << "id to be updated:" << id;

            // Extraction de la date en tant que QString
            QString dateStr = ui->dataTabletriki->item(row, 1)->text().split('T')[0];
            qDebug() << "date:" << dateStr;

            // Création de l'objet Transaction avec la date en tant que string
            Transaction t(
                id.toInt(), // ID
                dateStr.toStdString(), // Date
                ui->dataTabletriki->item(row, 2)->text().toFloat(), // Montant (correct column)
                ui->dataTabletriki->item(row, 3)->text().toStdString(), // Type (correct column)
                ui->dataTabletriki->item(row, 4)->text().toStdString(), // Description
                ui->dataTabletriki->item(row, 5)->text().toStdString(), // Catégorie
                ui->dataTabletriki->item(row, 6)->text().toStdString() // Mode de paiement
                );

            // Affichage d'une notification en fonction du succès de la mise à jour
            showNotification(t.update_transaction() ? "Transaction updated successfully!" : "Error updating transaction");
            onfetchDataTableBtnClickedtriki();
        });}
}

// generez des statisque en graph
void MainWindow::onGenerateStatisticsGraphBtnClickedtriki() {
    // Prepare data for the chart
    QSqlQuery query;
    query.prepare("SELECT CATEGORIE_TRANSACTION, SUM(MONTANT_TRANSACTION) AS TOTAL "
                  "FROM TRANSACTION "
                  "GROUP BY CATEGORIE_TRANSACTION");

    if (!query.exec()) {
        qDebug() << "Error fetching data for chart:" << query.lastError().text();
        showNotification("❌ Error generating statistics graph.");
        return;
    }

    // Create bar set
    QBarSet *barSet = new QBarSet("Total Amount");

    // Categories for X axis
    QStringList categories;

    // Populate data
    while (query.next()) {
        QString category = query.value(0).toString();
        float total = query.value(1).toFloat();
        *barSet << total;
        categories << category;
    }

    // Create series and add bar set
    QBarSeries *series = new QBarSeries();
    series->append(barSet);

    // Create chart
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Transaction Statistics by Category");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    // X axis
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    // Y axis
    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Total Amount");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    // Create chart view
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Display in new window
    QMainWindow *graphWindow = new QMainWindow(this);
    graphWindow->setCentralWidget(chartView);
    graphWindow->resize(800, 600);
    graphWindow->setWindowTitle("Statistics Chart");
    graphWindow->show();
}
// analyse predictive des   finnace inteeligent
void MainWindow::onpdfBtnClickedtriki(){
    Transaction t;
    showNotification(t.export_pdf() ? "Pdf exported successfully!" : "Error exporting pdf");

}

void MainWindow::onexcelBtnClickedtriki(){
    Transaction t;
    showNotification(t.export_excel() ? "Excel exported successfully!" : "Error exporting Excel");

}

void MainWindow::onSearchTextChangedtriki(const QString &text)
{
    for (int row = 0; row < ui->dataTabletriki->rowCount(); ++row) {
        bool matchFound = false;
        for (int col = 0; col < ui->dataTabletriki->columnCount(); ++col) {
            QTableWidgetItem *item = ui->dataTabletriki->item(row, col);
            if (item && item->text().contains(text, Qt::CaseInsensitive)) {
                matchFound = true;
                break;
            }
        }
        ui->dataTabletriki->setRowHidden(row, !matchFound);
    }
}

void MainWindow::onGeneratePieChartBtnClickedtriki() {
    // Préparer les données pour le graphique
    QSqlQuery query;
    query.prepare("SELECT CATEGORIE_TRANSACTION, SUM(MONTANT_TRANSACTION) AS TOTAL "
                  "FROM TRANSACTION "
                  "GROUP BY CATEGORIE_TRANSACTION");

    if (!query.exec()) {
        qDebug() << "Erreur lors de la récupération des données pour le graphique en cercle:" << query.lastError().text();
        showNotification("❌ Erreur lors de la génération du graphique en cercle.");
        return;
    }

    // Créer une série pour le graphique en cercle
    QPieSeries *series = new QPieSeries();

    // Remplir les données
    while (query.next()) {
        QString category = query.value(0).toString(); // Catégorie
        float total = query.value(1).toFloat();      // Montant total

        // Ajouter les données à la série
        series->append(category, total);
    }

    // Ajouter des étiquettes aux tranches
    for (auto slice : series->slices()) {
        slice->setLabel(QString("%1: %2%")
                            .arg(slice->label())
                            .arg(100 * slice->percentage(), 0, 'f', 1)); // Afficher le pourcentage
    }

    // Créer un graphique et y ajouter la série
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Répartition des Transactions par Catégorie");
    chart->legend()->setAlignment(Qt::AlignRight);

    // Créer une vue pour afficher le graphique
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Afficher le graphique dans une nouvelle fenêtre
    QMainWindow *graphWindow = new QMainWindow(this);
    graphWindow->setCentralWidget(chartView);
    graphWindow->resize(800, 600);
    graphWindow->setWindowTitle("Graphique en Cercle");
    graphWindow->show();
}


void MainWindow::onPredictiveAnalysisBtnClickedtriki() {
    QSqlQuery query;
    query.prepare(R"(
        SELECT
            TO_CHAR(DATE_TRANSACTION, 'YYYY-MM') AS MOIS,
            TYPE_TRANSACTION,
            SUM(MONTANT_TRANSACTION) AS TOTAL
        FROM TRANSACTION
        GROUP BY TO_CHAR(DATE_TRANSACTION, 'YYYY-MM'), TYPE_TRANSACTION
        ORDER BY MOIS ASC
    )");

    if (!query.exec()) {
        qDebug() << "Erreur lors de l'analyse prédictive :" << query.lastError().text();
        showNotification("❌ Erreur lors de l'analyse prédictive.");
        return;
    }

    QMap<QString, QList<QPair<QString, float>>> historique;

    while (query.next()) {
        QString mois = query.value(0).toString();
        QString type = query.value(1).toString();
        float total = query.value(2).toFloat();

        historique[type].append(qMakePair(mois, total));
    }

    QString resultText = "<html><head><style>"
                         "body { color: white; background-color: #121212; font-family: 'Segoe UI'; }"
                         ".title { font-size: 16pt; color: #00C853; }"
                         ".type { color: #FFAB00; font-weight: bold; font-size: 13pt; }"
                         ".mois { color: #40C4FF; }"
                         ".montant { color: #B9F6CA; }"
                         ".prediction { color: #FFD180; }"
                         "</style></head><body>";

    resultText += "<div class='title'>📊 Analyse Prédictive basée sur la tendance linéaire :</div><br>";

    for (const QString& type : historique.keys()) {
        QList<QPair<QString, float>> data = historique[type];

        resultText += QString("<div class='type'>🔹 Type : %1</div>").arg(type);

        for (const auto& entry : data) {
            resultText += QString("<div class='mois'>📅 %1 : <span class='montant'>💰 %2</span></div>")
                              .arg(entry.first)
                              .arg(entry.second, 0, 'f', 2);
        }

        if (data.size() >= 2) {
            float totalDiff = 0;
            for (int i = 1; i < data.size(); ++i) {
                totalDiff += data[i].second - data[i - 1].second;
            }

            float variation = totalDiff / (data.size() - 1);
            float lastValue = data.last().second;
            QDate lastDate = QDate::fromString(data.last().first + "-01", "yyyy-MM-dd");

            resultText += "<br><div class='prediction'>🔮 <b>Prévisions à venir :</b><br>";
            for (int i = 1; i <= 3; ++i) {
                QDate nextMonth = lastDate.addMonths(i);
                QString moisStr = nextMonth.toString("yyyy-MM");
                lastValue += variation;
                resultText += QString("➡️ %1 : 💰 %2<br>").arg(moisStr).arg(lastValue, 0, 'f', 2);
            }
            resultText += "</div><br>";
        } else {
            resultText += "<div style='color: #EF5350;'>❗ Pas assez de données pour cette catégorie.</div><br>";
        }
    }

    resultText += "</body></html>";

    // Créer une boîte personnalisée avec style
    QMessageBox msgBox;
    msgBox.setWindowTitle("🔍 Analyse Prédictive");
    msgBox.setTextFormat(Qt::RichText);
    msgBox.setText(resultText);
    msgBox.setStyleSheet("QMessageBox { background-color: #121212; color: white; } "
                         "QLabel { color: white; font-size: 10.5pt; } "
                         "QPushButton { background-color: #00C853; color: black; padding: 6px 12px; border-radius: 6px; }");
    msgBox.exec();
}

/*
void MainWindow::onChatMessageSent() {
    QString userMessage = ui->chatInput->text().trimmed();

    if (userMessage.isEmpty()) {
        ui->chatOutput->setText("❌ Veuillez entrer un message.");
        return;
    }

    QString botResponse;
    QString message = userMessage.toLower();

    if (message == "bonjour" || message == "salut") {
        botResponse = "Bonjour ! Comment puis-je vous aider ?";
    } else if (message == "comment ça va ?" || message == "ça va ?") {
        botResponse = "Je suis un programme, donc je vais toujours bien ! 😊 Et vous ?";
    } else if (message == "aide") {
        botResponse = "Voici quelques commandes que vous pouvez essayer :\n"
                      "- 'Afficher les transactions'\n"
                      "- 'Statistiques'\n"
                      "- 'Exporter en PDF'\n"
                      "- 'Exporter en Excel'\n"
                      "- 'Graphique en cercle'\n"
                      "- 'Analyse prédictive'";
    } else if (message == "afficher les transactions") {
        botResponse = "✅ Transactions en cours d'affichage...";
        ui->dataBtn->click(); // Simule le clic sur le bouton des données
    } else if (message == "statistiques") {
        botResponse = "📊 Génération du graphique en cours...";
        ui->GenerateStatisticsGraphBtn->click(); // Simule clic bouton statistiques
    } else if (message == "exporter en pdf") {
        botResponse = "📄 Exportation en PDF en cours...";
        ui->pdfBtn->click(); // Simule clic bouton Export PDF
    } else if (message == "exporter en excel") {
        botResponse = "📊 Exportation en Excel en cours...";
        ui->excelBtn->click(); // Simule clic bouton Export Excel
    } else if (message == "graphique en cercle") {
        botResponse = "🟠 Génération du graphique circulaire...";
        ui->circl_stat->click(); // Simule clic bouton Graphique cercle
    } else if (message == "analyse prédictive") {
        botResponse = "🔍 Analyse prédictive en cours...";
        ui->PredictiveAnalysisBtn->click(); // Simule clic Analyse prédictive
    } else if (message.contains("merci")) {
        botResponse = "Avec plaisir ! 😊 N'hésitez pas si vous avez d'autres questions.";
    } else if (message.contains("au revoir") || message.contains("bye")) {
        botResponse = "Au revoir ! Passez une excellente journée ! 😊";
    } else {
        botResponse = "🤖 Désolé, je ne comprends pas votre demande. Essayez 'Aide' pour voir les commandes disponibles.";
    }

    ui->chatOutput->setText(botResponse);
    ui->chatInput->clear();
}*/



/*void MainWindow::update_label()
{
    QByteArray data = A.read_from_arduino();
    serialBuffer += QString::fromUtf8(data);

    // Process complete messages (ending with ;)
    int endIndex;
    while ((endIndex = serialBuffer.indexOf(';')) >= 0) {
        QString completeMessage = serialBuffer.left(endIndex).trimmed();
        serialBuffer = serialBuffer.mid(endIndex + 1);

        qDebug() << "Complete message:" << completeMessage;

        if (completeMessage.startsWith("UID:")) {
            QString fullUid = completeMessage.mid(4).trimmed();
            qDebug() << "Processing UID:" << fullUid;

            int employeeId = Employer::getEmployeeIdByBadgeUID(fullUid);

            if (employeeId != -1) {
                qDebug() << "Access granted for employee:" << employeeId;

                insertBadgeRecord(fullUid);

                // Open door, etc.
            } else {
                qDebug() << "Access denied - no employee with UID:" << fullUid;

                // Deny access
            }
        }
        else if (completeMessage.startsWith("STATUS:")) {
            QString status = completeMessage.mid(7).trimmed();
            ui->label_status->setText("Door: " + status);
        }
    }
}*/

/*void MainWindow::insertBadgeRecord(const QString &uid)
{
    Employer e;
    // Get current employee ID (you might need to modify this)
    int employeeId = e.getEmployeeIdByBadgeUID(uid); // Implement this based on your auth system

    if (employeeId == -1) {
        qDebug() << "No employee ";
        return;
    }
    else{
        qDebug() << " employee exist  ";
        outBadgeRecord(uid);


    }

}*/

/*void  MainWindow::outBadgeRecord(const QString &uid ){


    Employer e;
    e.updateDate(uid);
    A.write_to_arduino("UNLOCK");


    qDebug() << "Badge record updated for UID:" << uid << "and employee ID:" << uid;
}*/
/**************************************** triki *****************************************/

/****************************************adem *******************************************/

void MainWindow::adem_onresetFormClicked(){
    ui->adem_description_reclamation->clear();
    ui->adem_resolution_reclamation->clear();
    ui->adem_priorite_reclamation->clear();
    ui->adem_date_reclamation->clear();
    ui->adem_etat_reclamation->clear();

}

void MainWindow::adem_onSubmitFormClicked() {
    QString date = ui->adem_date_reclamation->text();
    float priorite = ui->adem_priorite_reclamation->text().toFloat();
    QString description = ui->adem_description_reclamation->text();
    QString resolution = ui->adem_resolution_reclamation->text();
    QString etat = ui->adem_etat_reclamation->text();
    QString id_locataire = ui->adem_id_locataire->text();


    // Validation des champs de saisie
    if (date.isEmpty() || priorite <= 0 || resolution.isEmpty() || description.isEmpty() || etat.isEmpty() ) {
        showNotification("Please fill in all fields correctly.");
        return;
    }

    // Vérification de la validité des champs
    QRegExp dateRegex("\\d{4}-\\d{2}-\\d{2}");
    if (!dateRegex.exactMatch(date)) {
        showNotification("Invalid date format. Use YYYY-MM-DD.");
        return;
    }

    if (priorite <= 0) {
        showNotification("Priorite must be greater than 0.");
        return;
    }

    reclamation reclamation(0, date.toStdString(), priorite, description.toStdString(), etat.toStdString(), resolution.toStdString() , id_locataire.toStdString());
    if (reclamation.adem_ajouter_reclamation()) {
        showNotification("reclamation added successfully!");
    } else {
        showNotification("Error adding reclamation");
        qDebug() << "Error adding reclamation";
    }

}
// Fetch and display data in QTableWidget from database
void MainWindow::adem_onfetchDataTableBtnClicked() {
    reclamation r;
    QSqlQuery query = r.adem_afficher_reclamation();
    ui->dataTable->setRowCount(7);

    for(int row = 0; query.next(); row++) {
        ui->dataTable->insertRow(row);

        // Fill row with query data
        for(int col = 0; col < 7; col++)
            ui->dataTable->setItem(row, col, new QTableWidgetItem(query.value(col).toString()));

        // Add buttons
        auto updateBtn = new QPushButton("Update");
        auto deleteBtn = new QPushButton("Delete");
        ui->dataTable->setCellWidget(row, 7, updateBtn);
        ui->dataTable->setCellWidget(row, 8, deleteBtn);

        // Delete connection
        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {
            reclamation r;
            QString id = ui->dataTable->item(row, 0)->text();
            ui->dataTable->removeRow(row);
            showNotification(r.adem_delete_reclamation(id.toInt()) ?
                                 "reclamation deleted successfully!" :
                                 "Error deleting reclamation");
        });

        // Update connection
        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            QString id = ui->dataTable->item(row, 0)->text();
            QDate date = QDate::fromString(ui->dataTable->item(row, 1)->text(), "yyyy-MM-ddTHH:mm:ss.zzz");
            reclamation r (id.toInt(),
                          date.toString("yyyy-MM-dd").toStdString(),
                          ui->dataTable->item(row, 2)->text().toFloat(),
                          ui->dataTable->item(row, 3)->text().toStdString(),
                          ui->dataTable->item(row, 4)->text().toStdString(),
                          ui->dataTable->item(row, 5)->text().toStdString(),
                          ui->dataTable->item(row, 6)->text().toStdString());

            showNotification(r.adem_update_reclamation() ?
                                 "reclamation updated successfully!" :
                                 "Error updating reclamation");
        });
    }
}

void MainWindow::adem_onpdfBtnClicked(){
    reclamation r;
    r.adem_export_pdf();
}

void MainWindow::adem_onexcelBtnClicked(){
    reclamation r;
    r.adem_export_excel();
}

void MainWindow::on_bt_generate_clicked()
{
    QString userMessage = ui->userInputBot->text();

    ui->chatDisplay->append("<b style='color:blue'>User</b>: " + userMessage);

    ui->userInputBot->clear();

    QSettings settings("config.ini", QSettings::IniFormat);
    QString apiKey = settings.value("RapidAPI/apiKey").toString();
    QString endpoint = settings.value("RapidAPI/endpoint", "https://chatgpt-api8.p.rapidapi.com/").toString();

    QNetworkAccessManager *manager = new QNetworkAccessManager(this);

    QNetworkRequest request;
    request.setUrl(QUrl(endpoint));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("X-RapidAPI-Key", apiKey.toUtf8());
    request.setRawHeader("X-RapidAPI-Host", "chatgpt-api8.p.rapidapi.com");

    QJsonArray messagesArray;
    QJsonObject userMessageObject;
    userMessageObject["content"] = userMessage;
    userMessageObject["role"] = "user";
    messagesArray.append(userMessageObject);
    QJsonDocument doc(messagesArray);
    QByteArray postData = doc.toJson();

    QNetworkReply *reply = manager->post(request, postData);

    connect(reply, &QNetworkReply::finished, [=]() {
        if (reply->error() == QNetworkReply::NoError) {
            QByteArray responseData = reply->readAll();
            qDebug() << responseData;

            QJsonDocument jsonResponse = QJsonDocument::fromJson(responseData);
            QJsonObject responseObject = jsonResponse.object();

            if (responseObject.contains("text")) {
                QString botResponse = responseObject["text"].toString();
                ui->chatDisplay->append("<b style='color:green'>ChatGPT</b>: " + botResponse);
            } else {
                ui->chatDisplay->append("<b style='color:red'>Erreur</b>: Réponse invalide (champ 'text' manquant)");
            }
        } else {
            ui->chatDisplay->append("<b style='color:red'>Erreur</b>: " + reply->errorString());
        }
    });}
/****************************************feres *******************************************/
void MainWindow::onresetFormClickedferes()
{
    resetFormferes();
}

void MainWindow::resetFormferes()
{
    ui->idferes->clear();
    ui->nomferes->clear();
    ui->prenomferes->clear();
    ui->posteferes->clear();
    ui->numferes->clear();
    ui->emailferes->clear();
    ui->passwordferes->clear();
    ui->dateferes->clear();
    ui->genreferes->clear();
}

void MainWindow::onSubmitFormClickedferes()
{
    QString id=ui->idferes->text();
    QString nom=ui->nomferes->text();
    QString prenom=ui->prenomferes->text();
    QString poste=ui->posteferes->text();
    QString num=ui->numferes->text();
    QString email=ui->emailferes->text();
    QString password=ui->passwordferes->text();
    QString datee=ui->dateferes->text();
    QString genre=ui->genreferes->text();

    Employer emp(id,nom,prenom,poste,num,email,password,datee,genre);
    showNotification(emp.ajouterEmployer() ? "EMPLOYER added successfully!" : "Error adding ") ;
    onFetchDataClickedferes();
}

void MainWindow::onSearchTextChangedferes(const QString &searchText)
{
    for (int i = 0; i < ui->dataTableferes->rowCount(); ++i) {
        bool matchFound = false;

        // Check each column for a match
        for (int j = 0; j < ui->dataTableferes->columnCount() - 2; ++j) { // -2 to exclude action buttons
            QTableWidgetItem *item = ui->dataTableferes->item(i, j);
            if (item && item->text().contains(searchText, Qt::CaseInsensitive)) {
                matchFound = true;
                break;
            }
        }

        // Show or hide the row based on search match
        ui->dataTableferes->setRowHidden(i, !matchFound);
    }
}

void MainWindow::onFetchDataClickedferes()
{
    Employer emp;
    QSqlQuery query = emp.afficherEmployer();

    ui->dataTableferes->setRowCount(0);

    int row = 0;
    while (query.next()) {
        ui->dataTableferes->insertRow(row);
        ui->dataTableferes->setItem(row, 0, new QTableWidgetItem(query.value("id").toString()));
        ui->dataTableferes->setItem(row, 1, new QTableWidgetItem(query.value("nom").toString()));
        ui->dataTableferes->setItem(row, 2, new QTableWidgetItem(query.value("prenom").toString()));
        ui->dataTableferes->setItem(row, 3, new QTableWidgetItem(query.value("num").toString()));
        ui->dataTableferes->setItem(row, 4, new QTableWidgetItem(query.value("email").toString()));
        ui->dataTableferes->setItem(row, 5, new QTableWidgetItem(query.value("poste").toString()));
        ui->dataTableferes->setItem(row, 6, new QTableWidgetItem(query.value("password").toString()));
        ui->dataTableferes->setItem(row, 7, new QTableWidgetItem(query.value("datee").toString()));
        ui->dataTableferes->setItem(row, 8, new QTableWidgetItem(query.value("genre").toString()));

        // Create update and delete buttons for each row
        QPushButton *updateBtn = new QPushButton("Update");
        QPushButton *deleteBtn = new QPushButton("Delete");

        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            QString id = ui->dataTableferes->item(row, 0)->text();
            QString nom = ui->dataTableferes->item(row, 1)->text();
            QString prenom = ui->dataTableferes->item(row, 2)->text();
            QString num = ui->dataTableferes->item(row, 3)->text();
            QString email = ui->dataTableferes->item(row, 4)->text();
            QString poste = ui->dataTableferes->item(row, 5)->text();
            QString password = ui->dataTableferes->item(row, 6)->text();
            QString datee = ui->dataTableferes->item(row, 7)->text();
            QString genre = ui->dataTableferes->item(row, 8)->text();

            Employer emp(id, nom, prenom, poste, num, email, password, datee, genre);
            showNotification(emp.modifierEmployer() ? "Employer updated successfully!" : "Error updating employer");
        });

        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {onDeleteEmployerClickedferes(row); });

        ui->dataTableferes->setCellWidget(row, 9, updateBtn);
        ui->dataTableferes->setCellWidget(row, 10, deleteBtn);

        row++;
    }

    ui->dataTableferes->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    if (row == 0)
        QMessageBox::information(this, "Info", "No employers found.");

    qDebug() << "Number of employers displayed:" << row;
}

void MainWindow::onUpdateEmployerClickedferes(int row)
{
    if (isUpdatingferes) {
        QString id = ui->idferes->text();
        QString nom = ui->nomferes->text();
        QString prenom = ui->prenomferes->text();
        QString poste = ui->posteferes->text();
        QString num = ui->numferes->text();
        QString email = ui->emailferes->text();
        QString password = ui->passwordferes->text();
        QString datee = ui->dateferes->text();
        QString genre = ui->genreferes->text();

        Employer emp(id, nom, prenom, poste, num, email, password, datee, genre);
        if (emp.modifierEmployer()) {
            ui->dataTableferes->item(row, 1)->setText(nom);
            ui->dataTableferes->item(row, 2)->setText(prenom);
            ui->dataTableferes->item(row, 3)->setText(poste);
            ui->dataTableferes->item(row, 4)->setText(num);
            ui->dataTableferes->item(row, 5)->setText(email);
            ui->dataTableferes->item(row, 6)->setText(password);
            ui->dataTableferes->item(row, 7)->setText(datee);
            ui->dataTableferes->item(row, 8)->setText(genre);

            showNotification("Employer updated successfully!");
        } else {
            showNotification("Error updating employer.");
        }
    }
}

void MainWindow::onDeleteEmployerClickedferes(int row)
{
    if (ui->dataTableferes->item(row, 0)) {
        QString id = ui->dataTableferes->item(row, 0)->text();
        Employer emp;
        if (emp.supprimerEmployer(id)) {
            ui->dataTableferes->removeRow(row);
            ("Employer deleted successfully!");
        } else {
            showNotification("Failed to delete employer!");
        }
    } else {
        showNotification("Unable to retrieve selected employer data.");
    }
}




/*void MainWindow::exportToPDFferes()
{
    // Chemin fixe d'enregistrement
    QString fileName = "src";

    // Création du dossier si nécessaire
    QDir().mkpath(QFileInfo(fileName).absolutePath());

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    QString html = R"(
        <h1 style='color:#2e7d32;'>Liste des Employés</h1>
        <table border='1' cellspacing='0' cellpadding='5' style='border-collapse: collapse; font-family:Arial; font-size:10pt;'>
    )";

    // En-têtes
    html += "<tr>";
    for (int col = 0; col < ui->dataTableferes->columnCount() - 1; ++col) {
        html += "<th style='background-color:#a5d6a7;'>" + ui->dataTableferes->horizontalHeaderItem(col)->text() + "</th>";
    }
    html += "</tr>";

    // Données
    for (int row = 0; row < ui->dataTableferes->rowCount(); ++row) {
        html += "<tr>";
        for (int col = 0; col < ui->dataTableferes->columnCount() - 1; ++col) {
            QTableWidgetItem* item = ui->dataTableferes->item(row, col);
            html += "<td>" + (item ? item->text() : "") + "</td>";
        }
        html += "</tr>";
    }

    html += "</table>";
    doc.setHtml(html);
    doc.print(&printer);

    // ✅ Notification stylée
    QLabel *notification = new QLabel(this);
    notification->setText("✅ Exportation PDF réussie !");
    notification->setStyleSheet(R"(
        QLabel {
            background-color: #e8f5e9;
            color: #2e7d32;
            border: 1px solid #c8e6c9;
            padding: 10px 20px;
            border-radius: 10px;
            font-size: 14px;
            font-weight: bold;
        }
    )");
    notification->setAttribute(Qt::WA_DeleteOnClose);
    notification->setWindowFlags(Qt::FramelessWindowHint | Qt::ToolTip);
    notification->adjustSize();

    QPoint centerPos = this->geometry().center() - notification->rect().center();
    notification->move(centerPos);
    notification->show();

    QTimer::singleShot(2500, notification, &QWidget::close);
}*/

void MainWindow::exportToExcelferes()
{
    // Chemin du fichier d'export
    QString fileName = "Exports/employes.csv";
    QDir().mkpath(QFileInfo(fileName).absolutePath());

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "❌ Erreur", "Impossible de créer le fichier :\n" + fileName);
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    // En-têtes
    for (int col = 0; col < ui->dataTableferes->columnCount() - 1; ++col) {
        out << "\"" << ui->dataTableferes->horizontalHeaderItem(col)->text() << "\"";
        if (col < ui->dataTableferes->columnCount() - 2)
            out << ",";
    }
    out << "\n";

    // Données
    for (int row = 0; row < ui->dataTableferes->rowCount(); ++row) {
        for (int col = 0; col < ui->dataTableferes->columnCount() - 1; ++col) {
            QTableWidgetItem *item = ui->dataTableferes->item(row, col);
            out << "\"" << (item ? item->text() : "") << "\"";
            if (col < ui->dataTableferes->columnCount() - 2)
                out << ",";
        }
        out << "\n";
    }

    file.close();

    // ✅ Notification personnalisée
    QLabel *notification = new QLabel(this);
    notification->setText("✅ Exportation Excel réussie !");
    notification->setStyleSheet(R"(
        QLabel {
            background-color: #e8f5e9;
            color: #2e7d32;
            border: 1px solid #c8e6c9;
            padding: 10px 20px;
            border-radius: 10px;
            font-size: 14px;
            font-weight: bold;
        }
    )");
    notification->setAttribute(Qt::WA_DeleteOnClose);
    notification->setWindowFlags(Qt::FramelessWindowHint | Qt::ToolTip);
    notification->adjustSize();

    // Centrer par rapport à la fenêtre
    QPoint centerPos = this->geometry().center() - notification->rect().center();
    notification->move(centerPos);
    notification->show();

    // Fermer automatiquement après 2.5 secondes
    QTimer::singleShot(2500, notification, &QWidget::close);
}

void MainWindow::onStatsBtnClickedferes()
{
    QDialog statsDialog(this);
    statsDialog.setWindowTitle("Statistiques des EMPLOYER par GENRE");
    statsDialog.resize(600, 600);

    QVBoxLayout *layout = new QVBoxLayout(&statsDialog);

    // Requête pour les statistiques par statut
    QSqlQuery statusQuery("SELECT GENRE, COUNT(*) FROM EMPLOYER GROUP BY GENRE");
    QPieSeries *statusSeries = new QPieSeries();

    while (statusQuery.next()) {
        QString status = statusQuery.value(0).toString();
        int count = statusQuery.value(1).toInt();
        statusSeries->append(status + " (" + QString::number(count) + ")", count);
    }

    // Configuration du graphique
    QChart *statusChart = new QChart();
    statusChart->addSeries(statusSeries);
    statusChart->setTitle("Répartition des employer Genre");
    statusChart->legend()->setVisible(true);
    statusChart->legend()->setAlignment(Qt::AlignRight);

    QChartView *statusChartView = new QChartView(statusChart);
    statusChartView->setRenderHint(QPainter::Antialiasing);

    layout->addWidget(statusChartView);
    statsDialog.exec();
}


/**************************LIWA***********************************/


void MainWindow::showEventHistoryLiwa() {
    QSqlQuery query;

    // Prepare the query to fetch event details from the database
    query.prepare("SELECT NOM, DESCRIPTION, DATE_DEBUT FROM EVENEMENT");

    // Clear the TextBrowser before inserting new data
    ui->textBrowser->clear();

    if (query.exec()) {
        QString eventHistory;  // Variable to store the formatted event history
        QLocale locale(QLocale::English, QLocale::UnitedStates);  // Locale for date formatting

        int rowCount = 0;  // To track how many rows are returned
        while (query.next()) {
            rowCount++;

            // Get event details from the query
            QString eventName = query.value("NOM").toString();
            QString eventDescription = query.value("DESCRIPTION").toString();
            QString eventDateString = query.value("DATE_DEBUT").toString();

            // Debug: Log the fetched values
            qDebug() << "Event Name: " << eventName;
            qDebug() << "Event Description: " << eventDescription;
            qDebug() << "Event Date String: " << eventDateString;

            // Convert the date string to a QDate object
            QDate eventDate = locale.toDate(eventDateString, "dd-MMM-yy");

            // Debug: Log if the date conversion was successful
            if (eventDate.isValid()) {
                qDebug() << "Valid Date: " << eventDate.toString("dd-MM-yyyy");

                // Format the event date for display
                QString formattedDate = eventDate.toString("dd-MM-yyyy");

                // Append event details to the history string in HTML format
                eventHistory += QString("🗓 <b>%1</b> - %2<br>Date: <i>%3</i><br><br>")
                                    .arg(eventName)
                                    .arg(eventDescription)
                                    .arg(formattedDate);
            } else {
                // If the date is invalid, log a debug message
                qDebug() << "Invalid date format for event: " << eventDateString;
            }
        }

        // If there are events, set the HTML content of the TextBrowser; otherwise, display a message
        if (rowCount > 0) {
            ui->textBrowser->setHtml(eventHistory);
        } else {
            ui->textBrowser->setText("Aucun événement trouvé.");
        }
    } else {
        // If the query execution fails, log the SQL error
        qDebug() << "SQL Error: " << query.lastError().text();
    }
}



void MainWindow::showPastEventsLiwa() {
    QSqlQuery query;
    QDate currentDate = QDate::currentDate();

    // Convert current date to SQL format 'yyyy-MM-dd'
    QString currentDateString = currentDate.toString("yyyy-MM-dd");

    // Prepare SQL query to fetch past events
    query.prepare("SELECT NOM, DESCRIPTION, DATE_DEBUT FROM EVENEMENT WHERE DATE_DEBUT < :currentDate");
    query.bindValue(":currentDate", currentDateString);

    if (query.exec()) {
        ui->list2->clear();  // Clear the previous list

        while (query.next()) {
            // Retrieve event details
            QString eventName = query.value("NOM").toString();
            QString eventDescription = query.value("DESCRIPTION").toString();
            QString eventDateString = query.value("DATE_DEBUT").toString();

            // Since the date format in your database is 'yyyy-MM-dd',
            // we just need to convert it to 'dd-MM-yyyy' format for display.
            QDate eventDate = QDate::fromString(eventDateString, "yyyy-MM-dd");

            // Check if the date is valid
            if (eventDate.isValid()) {
                // Convert event date to 'dd-MM-yyyy' format for display
                QString eventDateFormatted = eventDate.toString("dd-MM-yyyy");

                // Format the list item with event details
                QString eventDetails = QString("%1 - %2\nDate: %3")
                                           .arg(eventName)
                                           .arg(eventDescription)
                                           .arg(eventDateFormatted);

                // Add event details to the list widget
                ui->list2->addItem(eventDetails);
            } else {
                qDebug() << "Invalid date format for event: " << eventDateString;
            }
        }
    } else {
        qDebug() << "SQL Error: " << query.lastError().text();
    }
}

void MainWindow::on_btnShowStatistics_clickedLiwa()
{
    // Create the query to fetch event statistics sorted by DATE_DEBUT
    QSqlQuery query;
    query.prepare("SELECT * FROM EVENEMENT ORDER BY DATE_DEBUT");

    if (!query.exec()) {
        QMessageBox::warning(this, "Error", "Failed to retrieve event statistics.");
        return;
    }

    int eventCount = 0;
    qint64 totalDuration = 0;
    QMap<int, int> monthEventCount;  // Store event count per month (1-12)

    while (query.next()) {
        QString eventName = query.value("NOM").toString();
        QDateTime eventStartDate = query.value("DATE_DEBUT").toDateTime();
        QDateTime eventEndDate = query.value("DATE_FIN").toDateTime();

        totalDuration += eventStartDate.secsTo(eventEndDate);
        eventCount++;

        int month = eventStartDate.date().month();  // Extract month number
        monthEventCount[month]++;  // Increment count for the corresponding month
    }

    // Create BarSet and Axis for the Chart
    QBarSet *set = new QBarSet("Number of Events");
    QBarCategoryAxis *axis = new QBarCategoryAxis();

    QStringList monthNames = { "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                              "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

    // Fill data for all 12 months
    for (int month = 1; month <= 12; ++month) {
        *set << monthEventCount.value(month, 0);  // Count for each month
        axis->append(monthNames.at(month - 1));  // Add month name to axis
    }

    // Create and set up the Chart
    QBarSeries *series = new QBarSeries();
    series->append(set);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Events Distribution by Month");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    chart->createDefaultAxes();  // Create Y Axis
    chart->setAxisX(axis, series);  // Assign the month axis to the series

    // Create Chart View
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Create Dialog to Display Statistics
    QDialog *statsDialog = new QDialog(this);
    statsDialog->setWindowTitle("Event Statistics");
    statsDialog->setFixedSize(800, 600);  // Make it larger

    QVBoxLayout *layout = new QVBoxLayout(statsDialog);
    layout->addWidget(chartView);
    statsDialog->setLayout(layout);
    statsDialog->exec();

    // Show total events and average duration in days
    double averageDurationDays = (eventCount == 0) ? 0 : static_cast<double>(totalDuration) / eventCount / 86400.0;

    QMessageBox msgBox;
    msgBox.setWindowTitle("Statistics Summary");
    msgBox.setText(
        QString("Total Events: %1\nAverage Duration: %2 days")
            .arg(eventCount)
            .arg(QString::number(averageDurationDays, 'f', 2))  // 2 decimal places
        );
    msgBox.setStyleSheet("QLabel { color: black; } QMessageBox { background-color: white; }");
    msgBox.exec();
}

void MainWindow::showEventLiwa(QShowEvent *event) {
    // Call the function to show past events
}

void MainWindow::on_showPastEventsButton_clickedLiwa() {
    showPastEventsLiwa();
}

void MainWindow::applySearchFilter(const QString &text) {
    QString filterText = text.toLower();

    // Tente de détecter si c'est une date dans le format "dd/MM/yy"
    QDate inputDate = QDate::fromString(text, "dd/MM/yy");
    bool isDate = inputDate.isValid();

    for (int row = 0; row < ui->dataTable->rowCount(); ++row) {
        bool match = false;

        for (int col = 0; col < ui->dataTable->columnCount(); ++col) {
            QTableWidgetItem *item = ui->dataTable->item(row, col);
            if (!item)
                continue;

            QString cellText = item->text().toLower();

            // Si c'est une date recherchée, on tente la comparaison de date formatée
            if (isDate && QDate::fromString(cellText, "dd/MM/yy") == inputDate) {
                match = true;
                break;
            }

            // Sinon, recherche classique texte
            if (cellText.contains(filterText)) {
                match = true;
                break;
            }
        }

        ui->dataTable->setRowHidden(row, !match);
    }
}
void MainWindow::loadEventsForDate(const QDate &date) {
    ui->list->clear();

    QSqlQuery query;

    // On formate la date au format de la BDD (01/01/25)
    QString formattedDate = date.toString("dd/MM/yy");

    // Requête corrigée
    query.prepare("SELECT NOM, DESCRIPTION FROM EVENEMENT WHERE DATE_DEBUT = :date");
    query.bindValue(":date", formattedDate);

    if (query.exec()) {
        bool found = false;
        while (query.next()) {
            found = true;
            QString eventName = query.value("NOM").toString();
            QString description = query.value("DESCRIPTION").toString();
            ui->list->addItem(eventName + ": " + description);
        }

        if (!found) {
            ui->list->addItem("Aucun événement ce jour-là.");
        }
    } else {
        qDebug() << "Erreur SQL:" << query.lastError().text();
    }
}



void MainWindow::onCalendrierClicked() {
    ui->stackedWidget_3->setCurrentIndex(2); // Page des rapports
    onfetchDataTableBtnClickedLiwa();
}


void MainWindow::keyPressEvent(QKeyEvent *event) {
    /*
    if (event->modifiers() & Qt::ControlModifier) {
        if (event->key() == Qt::Key_Tab) {
            // Ctrl + Tab : Passer à l'index suivant
            int currentIndex = ui->stackedWidget_3->currentIndex();
            int nextIndex = (currentIndex + 1) % ui->stackedWidget_3->count();
            ui->stackedWidget_3->setCurrentIndex(nextIndex);
        }
        else if (event->key() == Qt::Key_Backtab) {
            // Ctrl + Shift + Tab : Passer à l'index précédent
            int currentIndex = ui->stackedWidget_3->currentIndex();
            int prevIndex = (currentIndex - 1 + ui->stackedWidget_3->count()) % ui->stackedWidget_3->count();
            ui->stackedWidget_3->setCurrentIndex(prevIndex);
        }
    }

     Appeler la méthode de base pour ne pas interférer avec d'autres événements de clavier
    QMainWindow::keyPressEvent(event);*/
}

void MainWindow::onresetFormClickedLiwa() {
    ui->nom_evenement->clear();
    ui->description_evenement->clear();
    QDate defaultDate(2025, 1, 1);
    ui->date_debut_evenement->setDate(defaultDate);
    ui->date_fin_evenement->setDate(defaultDate);
}



void MainWindow::onSubmitFormClickedLiwa() {
    // Extract data from form
    QString nom = ui->nom_evenement->text();
    QString description = ui->description_evenement->text();
    QDate date_debut = ui->date_debut_evenement->date();
    QDate date_fin = ui->date_fin_evenement->date();

    // Clean and validate input
    nom = nom.trimmed();
    description = description.trimmed();

    // Validation
    if (nom.isEmpty()) {
        showNotification("❌ Event name is required.");
        return;
    }
    if (description.isEmpty()) {
        showNotification("❌ Description is required.");
        return;
    }
    if (!date_debut.isValid() || !date_fin.isValid()) {
        showNotification("❌ Invalid dates.");
        return;
    }
    if (date_debut > date_fin) {
        showNotification("❌ End date must be after start date.");
        return;
    }

    // Create event object
    Evenement evenement(
        0, // ID will be auto-generated
        nom.toStdString(),
        description.toStdString(),
        date_debut.toString("yyyy-MM-dd").toStdString(),
        date_fin.toString("yyyy-MM-dd").toStdString()
        );

    // Add to database
    bool success = evenement.ajouter_evenement();
    showNotification(success ? "Event added successfully!" : "Error adding event");

    if (success) {
        onresetFormClickedLiwa();
        onfetchDataTableBtnClickedLiwa(); // Refresh the table
    }
}

void MainWindow::onfetchDataTableBtnClickedLiwa() {
    Evenement e;
    QSqlQuery query = e.afficher_evenement();
    int nb_rows = ui->nb->currentText().toInt();

    ui->dataTable->setSortingEnabled(false);
    ui->dataTable->setRowCount(0);
    ui->dataTable->setColumnCount(7); // ID, Name, Description, Start Date, End Date, Update, Delete
    ui->dataTable->setHorizontalHeaderLabels({"ID", "Name", "Description", "Start Date", "End Date", "", ""});

    for(int row = 0; query.next() && row < nb_rows; row++) {
        ui->dataTable->insertRow(row);
        ui->dataTable->setItem(row, 0, new QTableWidgetItem(query.value("ID_EVENEMENT").toString()));
        ui->dataTable->setItem(row, 1, new QTableWidgetItem(query.value("NOM").toString()));
        ui->dataTable->setItem(row, 2, new QTableWidgetItem(query.value("DESCRIPTION").toString()));
        ui->dataTable->setItem(row, 3, new QTableWidgetItem(query.value("DATE_DEBUT").toString()));
        ui->dataTable->setItem(row, 4, new QTableWidgetItem(query.value("DATE_FIN").toString()));

        auto updateBtn = new QPushButton("Update");
        auto deleteBtn = new QPushButton("Delete");
        ui->dataTable->setCellWidget(row, 5, updateBtn);
        ui->dataTable->setCellWidget(row, 6, deleteBtn);

        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {
            Evenement e;
            QString id = ui->dataTable->item(row, 0)->text();
            bool success = e.supprimer_evenement(id.toInt());
            showNotification(success ? "Event deleted successfully!" : "Error deleting event");
            if (success) onfetchDataTableBtnClickedLiwa();
        });

        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            Evenement e(
                ui->dataTable->item(row, 0)->text().toInt(),
                ui->dataTable->item(row, 1)->text().toStdString(),
                ui->dataTable->item(row, 2)->text().toStdString(),
                ui->dataTable->item(row, 3)->text().toStdString(),
                ui->dataTable->item(row, 4)->text().toStdString()
                );

            bool success = e.modifier_evenement();
            showNotification(success ? "Event updated successfully!" : "Error updating event");
            if (success) onfetchDataTableBtnClickedLiwa();
        });
    }

    ui->dataTable->setSortingEnabled(true);
}

void MainWindow::onpdfBtnClickedLiwa() {
    Evenement e;
    showNotification(e.exporter_pdfLiwa() ? "PDF exported successfully!" : "Error exporting PDF");
}

void MainWindow::onexcelBtnClickedLiwa() {
    Evenement e;
    showNotification(e.exporter_excelLiwa() ? "Excel exported successfully!" : "Error exporting Excel");
}



/**************************LIWA***********************************/









/****************************;OE;EN*****************************/

void MainWindow::onresetFormClickedmoemen() {
    ui->id_boutique->clear();
    ui->nom_boutique->clear();
    ui->type_commerce->clear();
    ui->superficie->clear();
    ui->emplacement->clear();
    // Si vous avez d'autres champs, ajoutez-les ici
}



void MainWindow::onfetchDataTableBtnClickedmoemen() {
    Boutique b;
    QSqlQueryModel *model = b.afficher_boutique();

    // Effacer le contenu actuel du tableau
    ui->dataTable->clearContents();
    ui->dataTable->setRowCount(0);

    // Définir les en-têtes de colonnes si ce n'est pas déjà fait
    QStringList headers;
    headers << "ID" << "Nom" << "Superficie" << "Emplacement" << "Type Commerce" << "Statut";
    ui->dataTable->setColumnCount(headers.size() + 2); // +2 pour les colonnes des boutons
    ui->dataTable->setHorizontalHeaderLabels(headers);

    // Remplir le tableau avec les données
    for (int row = 0; row < model->rowCount(); ++row) {
        ui->dataTable->insertRow(row);

        // Ajouter les données dans chaque colonne
        ui->dataTable->setItem(row, 0, new QTableWidgetItem(model->data(model->index(row, 0)).toString()));
        ui->dataTable->setItem(row, 1, new QTableWidgetItem(model->data(model->index(row, 1)).toString()));
        ui->dataTable->setItem(row, 2, new QTableWidgetItem(model->data(model->index(row, 2)).toString()));
        ui->dataTable->setItem(row, 3, new QTableWidgetItem(model->data(model->index(row, 3)).toString()));
        ui->dataTable->setItem(row, 4, new QTableWidgetItem(model->data(model->index(row, 4)).toString()));
        ui->dataTable->setItem(row, 5, new QTableWidgetItem(model->data(model->index(row, 5)).toString()));

        // Ajouter les boutons d'action
        QPushButton* updateBtn = new QPushButton("Update");
        QPushButton* deleteBtn = new QPushButton("Delete");

        ui->dataTable->setCellWidget(row, 6, updateBtn);
        ui->dataTable->setCellWidget(row, 7, deleteBtn);

        // Connecter les boutons aux slots
        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {
            QString id = ui->dataTable->item(row, 0)->text();
            Boutique b;
            if(b.supprimer_boutique(id.toInt())) {
                showNotification("Boutique deleted successfully!");
                onfetchDataTableBtnClickedmoemen(); // Refresh the table
            } else {
                showNotification("Error deleting Boutique");
            }
        });

        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            // Récupérer les données de la ligne sélectionnée
            QString id = ui->dataTable->item(row, 0)->text();
            QString nom = ui->dataTable->item(row, 1)->text();
            QString superficie = ui->dataTable->item(row, 2)->text();
            QString emplacement = ui->dataTable->item(row, 3)->text();
            QString type_commerce = ui->dataTable->item(row, 4)->text();
            QString statut = ui->dataTable->item(row, 5)->text();

            // Créer un objet Boutique avec les données
            Boutique b(id, nom, superficie, emplacement, type_commerce, statut);

            if(b.update_boutique(id.toInt())) {
                showNotification("Boutique updated successfully!");
                onfetchDataTableBtnClickedmoemen(); // Refresh the table
            } else {
                showNotification("Error updating Boutique");
            }
        });
    }

    // Ajuster la taille des colonnes pour s'adapter au contenu
    ui->dataTable->resizeColumnsToContents();
}
void MainWindow::on_chercher_clickedmoemen()
{
    Boutique b;

    QString searchTerm = ui->rechercher->text().trimmed();
    QSqlQueryModel *model = b.rechercher(searchTerm);

    // Vider le tableau existant
    ui->dataTable->setRowCount(0);

    // Configurer les colonnes
    ui->dataTable->setColumnCount(model->columnCount());

    // Ajouter les en-têtes
    QStringList headers;
    for (int i = 0; i < model->columnCount(); ++i) {
        headers << model->headerData(i, Qt::Horizontal).toString();
    }
    ui->dataTable->setHorizontalHeaderLabels(headers);

    // Remplir avec les données
    for (int row = 0; row < model->rowCount(); ++row) {
        ui->dataTable->insertRow(row);
        for (int col = 0; col < model->columnCount(); ++col) {
            QTableWidgetItem *item = new QTableWidgetItem(
                model->data(model->index(row, col)).toString());
            ui->dataTable->setItem(row, col, item);
        }
    }

    if (searchTerm.isEmpty() || model->rowCount() == 0) {
        showNotification("Aucun client trouvé !");

    }
}


void MainWindow::on_excelBtn_clickedmoemen()
{
    QString filePath = QFileDialog::getSaveFileName(this, "Enregistrer en CSV",
                                                    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/liste_boutiques.csv",
                                                    "CSV Files (*.csv)");
    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        showNotification("Erreur Impossible de créer le fichier !");
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    // En-tête
    out << "ID Boutique;Nom;Superficie;Emplacement;Type Commerce;Statut\n";

    // Données
    Boutique b;
    QSqlQueryModel *model = b.afficher_boutique();

    // Correction: Utiliser le modèle pour récupérer les données au lieu d'une requête non déclarée
    for (int row = 0; row < model->rowCount(); ++row) {
        out << model->data(model->index(row, 0)).toString() << ";"
            << model->data(model->index(row, 1)).toString() << ";"
            << model->data(model->index(row, 2)).toString() << ";"
            << model->data(model->index(row, 3)).toString() << ";"
            << model->data(model->index(row, 4)).toString() << ";"
            << model->data(model->index(row, 5)).toString() << "\n";
    }

    file.close();
    showNotification("Succès Export CSV terminé avec succès !");

}



// Slot pour gérer le clic sur le bouton stat
void MainWindow::on_stat_clickedmoemen()
{
    Boutique b;

    // Créer une nouvelle fenêtre/dialog pour afficher le graphique
    QDialog *chartDialog = new QDialog(this);
    chartDialog->setWindowTitle("Statistiques des boutiques");
    chartDialog->setModal(true);  // Modal pour empêcher l'interaction avec la fenêtre principale

    // Créer un layout pour la fenêtre
    QVBoxLayout *layout = new QVBoxLayout(chartDialog);

    // Obtenir le graphique depuis votre fonction
    QChartView *chartView = b.statistiques();

    // Ajouter le graphique à la fenêtre
    layout->addWidget(chartView);

    // Afficher la fenêtre
    chartDialog->resize(500, 400);  // Taille appropriée
    chartDialog->exec();  // Affiche la fenêtre modale

    // Nettoyage automatique quand la fenêtre est fermée
    chartDialog->deleteLater();
}


void MainWindow::on_trier_activatedmoemen(int index) {
    QString critere;
    Boutique b;

    switch (index) {
    case 0: critere = "ID"; break;
    case 1: critere = "Nom"; break;
    case 2: critere = "Superficie"; break;
    case 3: critere = "Emplacement"; break;
    case 4: critere = "Type"; break;
    case 5: critere = "Statut"; break;
    default: critere = "ID"; break;
    }

    QSqlQueryModel *model = b.trier(critere);

    // Effacer le contenu actuel du tableau
    ui->dataTable->clearContents();
    ui->dataTable->setRowCount(0);

    // Définir les en-têtes de colonnes
    QStringList headers;
    headers << "ID" << "Nom" << "Superficie" << "Emplacement" << "Type Commerce" << "Statut";
    ui->dataTable->setColumnCount(headers.size());
    ui->dataTable->setHorizontalHeaderLabels(headers);

    // Remplir le tableau avec les données
    for (int row = 0; row < model->rowCount(); ++row) {
        ui->dataTable->insertRow(row);
        for (int col = 0; col < model->columnCount(); ++col) {
            QTableWidgetItem *item = new QTableWidgetItem(
                model->data(model->index(row, col)).toString());
            ui->dataTable->setItem(row, col, item);
        }

        // Ajouter les boutons d'action (comme dans votre fonction onfetchDataTableBtnClicked)
        QPushButton* updateBtn = new QPushButton("Modifier");
        QPushButton* deleteBtn = new QPushButton("Supprimer");

        ui->dataTable->setCellWidget(row, 6, updateBtn);
        ui->dataTable->setCellWidget(row, 7, deleteBtn);

        // Connecter les boutons aux slots
        connect(deleteBtn, &QPushButton::clicked, this, [this, row]() {
            QString id = ui->dataTable->item(row, 0)->text();
            Boutique b;
            if(b.supprimer_boutique(id.toInt())) {
                showNotification("Boutique supprimée avec succès");
                on_trier_activatedmoemen(ui->trier->currentIndex()); // Rafraîchir avec le tri actuel
            } else {
                showNotification("Erreur lors de la suppression");
            }
        });

        connect(updateBtn, &QPushButton::clicked, this, [this, row]() {
            // Récupérer les données de la ligne sélectionnée
            QString id = ui->dataTable->item(row, 0)->text();
            QString nom = ui->dataTable->item(row, 1)->text();
            QString superficie = ui->dataTable->item(row, 2)->text();
            QString emplacement = ui->dataTable->item(row, 3)->text();
            QString type_commerce = ui->dataTable->item(row, 4)->text();
            QString statut = ui->dataTable->item(row, 5)->text();

            // Créer un objet Boutique avec les données
            Boutique b(id, nom, superficie, emplacement, type_commerce, statut);

            if(b.update_boutique(id.toInt())) {
                showNotification("Boutique mise à jour avec succès");
                on_trier_activatedmoemen(ui->trier->currentIndex()); // Rafraîchir avec le tri actuel
            } else {
                showNotification("Erreur lors de la mise à jour");
            }
        });
    }

    // Ajuster la taille des colonnes
    ui->dataTable->resizeColumnsToContents();
}






void MainWindow::setupValidatorsmoemen() {
    // Appliquer les validateurs aux champs de saisie
    ui->id_boutique->setValidator(Boutique::getIdValidator());
    ui->nom_boutique->setValidator(Boutique::getNomValidator());
    ui->superficie->setValidator(Boutique::getSuperficieValidator());
    ui->emplacement->setValidator(Boutique::getEmplacementValidator());
    ui->type_commerce->setValidator(Boutique::getTypeCommerceValidator());
}

void MainWindow::onSubmitFormClickedmoemen() {
    QString nom_boutique = ui->nom_boutique->text().trimmed();
    QString id_boutique = ui->id_boutique->text().trimmed();
    QString type_commerce = ui->type_commerce->text().trimmed();
    QString superficie = ui->superficie->text().trimmed();
    QString emplacement = ui->emplacement->text().trimmed();

    // Validation des champs
    if (id_boutique.isEmpty() || !Boutique::validateId(id_boutique)) {
        showNotification("ID invalide. Doit contenir 1 à 10 chiffres.");
        ui->id_boutique->setFocus();
        return;
    }

    if (nom_boutique.isEmpty() || !Boutique::validateNom(nom_boutique)) {
        showNotification("Nom invalide. Doit contenir 2 à 50 lettres.");
        ui->nom_boutique->setFocus();
        return;
    }

    if (superficie.isEmpty() || !Boutique::validateSuperficie(superficie)) {
        showNotification("Superficie invalide. Doit être un nombre positif (max 9999.99).");
        ui->superficie->setFocus();
        return;
    }

    if (emplacement.isEmpty() || !Boutique::validateEmplacement(emplacement)) {
        showNotification("Emplacement invalide. Doit contenir 5 à 100 caractères.");
        ui->emplacement->setFocus();
        return;
    }

    if (type_commerce.isEmpty() || !Boutique::validateTypeCommerce(type_commerce)) {
        showNotification("Type invalide. Doit contenir 2 à 100 caractères.");
        ui->type_commerce->setFocus();
        return;
    }

    Boutique b(id_boutique, nom_boutique, superficie, emplacement, type_commerce, "true");
    if (b.ajouter_boutique()) {
        showNotification("Boutique ajoutée avec succès!");
    } else {
        showNotification("Erreur lors de l'ajout de la boutique");
        qDebug() << "Error adding Boutique";
    }
}
void MainWindow::on_pdfBtn_clickedmoemen()
{
    QString filePath = QFileDialog::getSaveFileName(this, "Enregistrer en PDF",
                                                    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/liste_boutiques.pdf",
                                                    "PDF Files (*.pdf)");
    if (filePath.isEmpty()) return;

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);
    printer.setPageMargins(QMarginsF(10, 10, 10, 10));
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Landscape);

    QPainter painter(&printer);
    if (!painter.isActive()) {
        showNotification("Erreur Impossible d'ouvrir le fichier PDF pour l'écriture.");
        return;
    }

    int yPosition = 50;
    QPixmap logo(":/Img/src/img/BUY_WAY_LOGO.png");
    if (!logo.isNull()) {
        int logoWidth = 1200;
        int logoHeight = 1200;
        painter.drawPixmap(QRect(50, yPosition, logoWidth, logoHeight), logo);
        yPosition += logoHeight + 50;
    }

    // Titre centré
    QString title = "Liste des Boutiques";
    QFont titleFont("Arial", 16, QFont::Bold);
    painter.setFont(titleFont);
    painter.setPen(Qt::black);

    int pageWidth = printer.pageRect(QPrinter::DevicePixel).width();
    int textWidth = painter.fontMetrics().horizontalAdvance(title);
    int xTitlePosition = (pageWidth - textWidth) / 2;

    painter.drawText(xTitlePosition, yPosition, title);
    yPosition += 50;

    // Récupération des données
    Boutique b;
    QSqlQueryModel* model =  b. afficher_boutique();
    if (!model || model->rowCount() == 0) {
        painter.end();
        showNotification("Erreur Aucune donnée à exporter !");

        return;
    }

    // Définition des largeurs de colonnes
    QVector<int> columnWidths;
    columnWidths << 1000;  // ID Boutique
    columnWidths << 2000;  // Nom
    columnWidths << 1500;  // Superficie
    columnWidths << 2000;  // Emplacement
    columnWidths << 2000;  // Type Commerce
    columnWidths << 1200;  // Statut

    // Calcul de la largeur totale du tableau
    int tableWidth = 0;
    for (int width : columnWidths) {
        tableWidth += width;
    }
    int xTablePosition = (pageWidth - tableWidth) / 2;

    // En-tête du tableau
    QFont headerFont("Arial", 12, QFont::Bold);
    painter.setFont(headerFont);
    painter.setBrush(QColor(200, 200, 200));
    painter.setPen(QColor(0, 0, 128));

    int currentX = xTablePosition;
    for (int col = 0; col < model->columnCount(); ++col) {
        QRect headerRect(currentX, yPosition, columnWidths[col], 700);
        painter.fillRect(headerRect, QColor(200, 200, 200));
        painter.drawRect(headerRect);
        painter.drawText(headerRect, Qt::AlignCenter, model->headerData(col, Qt::Horizontal).toString());
        currentX += columnWidths[col];
    }
    yPosition += 700;

    // Données du tableau
    QFont cellFont("Arial", 11);
    painter.setFont(cellFont);

    int rowIndex = 0;
    for (int row = 0; row < model->rowCount(); ++row) {
        painter.setPen(Qt::black);
        if (rowIndex % 2 == 1) {
            painter.setBrush(QColor(230, 230, 230));
        } else {
            painter.setBrush(Qt::white);
        }

        currentX = xTablePosition;
        for (int col = 0; col < model->columnCount(); ++col) {
            QString cellText = model->data(model->index(row, col)).toString();
            QRect cellRect(currentX, yPosition, columnWidths[col], 700);
            painter.drawRect(cellRect);
            painter.drawText(cellRect, Qt::AlignCenter, cellText);
            currentX += columnWidths[col];
        }

        yPosition += 700;
        rowIndex++;

        // Gestion du saut de page
        if (yPosition + 700 > printer.pageRect(QPrinter::DevicePixel).height() - 100) {
            printer.newPage();
            yPosition = 50;

            // Redessiner l'en-tête sur la nouvelle page
            currentX = xTablePosition;
            painter.setFont(headerFont);
            painter.setBrush(QColor(200, 200, 200));
            painter.setPen(QColor(0, 0, 128));

            for (int col = 0; col < model->columnCount(); ++col) {
                QRect headerRect(currentX, yPosition, columnWidths[col], 700);
                painter.fillRect(headerRect, QColor(200, 200, 200));
                painter.drawRect(headerRect);
                painter.drawText(headerRect, Qt::AlignCenter, model->headerData(col, Qt::Horizontal).toString());
                currentX += columnWidths[col];
            }
            yPosition += 700;

            painter.setFont(cellFont);
        }
    }

    // Pied de page
    QFont footerFont("Arial", 10);
    footerFont.setItalic(true);
    painter.setFont(footerFont);
    painter.setPen(Qt::black);

    QDateTime now = QDateTime::currentDateTime();
    QString footerText = QString("Rapport généré le %1 à %2")
                             .arg(now.date().toString("dd/MM/yyyy"))
                             .arg(now.time().toString("hh:mm:ss"));
    int footerWidth = painter.fontMetrics().horizontalAdvance(footerText);
    int xFooterPosition = (pageWidth - footerWidth) / 2;

    yPosition += 250;
    painter.drawText(xFooterPosition, yPosition, footerText);

    painter.end();
    showNotification("Succès Le fichier PDF a été enregistré avec succès !");

}


