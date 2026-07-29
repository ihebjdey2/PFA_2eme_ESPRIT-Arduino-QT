#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "smsmanager.h"
#include "qboxlayout.h"
#include <QMainWindow>
#include <QPropertyAnimation>
#include <QSqlQuery>
#include <QWidget>
#include <QDate>
#include <QIcon>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void setupUi(QMainWindow *MainWindow);
    void showNotification(const QString &message, const QString &type = "info");
    void initArduino();
    void readSerialData();



private slots:
    void setupSMSIntegration();
    void toggleMenu();
    void closeWindow();
    void minimizeWindow();
    void restoreWindow();
    void onSettingsClicked();
    void showInformationPage();
    void showHelpPage();
    void onCloseCenterMenuClicked();

    // data
    void onBoutiqueDataBtnClicked();
    void onTransactionDataBtnClicked();
    void onLocatairesDataBtnClicked();
    void onEmployerDataBtnClicked();
    void onReclamationDataBtnClicked();
    void onEvenementDataBtnClicked();
    void onVisitorsDataBtnClicked();
    void onremployerDataBtnClicked();
    // reports
    void onlocataireReportBtnClicked();
    void ontransactionReportBtnClicked();
    void onemployerReportBtnClicked();
    void onevenementReportBtnClicked();





    void onHomeBtnClicked();
    void onDataBtnClicked();
    void onReportBtnClicked();
    void onMoreMenuBtnClicked();
    void onProfileMenuBtnClicked();
    void onCloseRightMenuClicked();
    void onCloseNotificationBtnClicked();
    //
    void onResetFormClicked();
    void onSubmitFormClicked();
    void onFetchDataTableBtnClicked();
    void onPdfBtnClicked();
    void onExcelBtnClicked();
    void onSearchTextChanged(const QString &searchText);
    void onPageChanged(int index);
    void onColumnHeaderClicked(int column);
    void onSortButtonClicked();
    void showSMSDialog(const QString &phone, const QString &initialMessage);
    void onStatsBtnClicked();
    void onBackBtnClicked();
    void on_sendButton_clicked();
    void onSmsSent(bool success, const QString& error);
    void onAjoutAutoClicked();
    void onSmsButtonClicked();
    void onreclamationReportBtnClicked();
    //

    /*triki*/
    void onCurrentRadioClickedtriki();
    void onSubmitFormClickedtriki();
    void onresetFormClickedtriki();
    void populateTransactionComboBoxtriki();
    void onfetchDataTableBtnClickedtriki();
    void onfetchDataTableSearchBtnClickedtriki();
    void onfetchDataTableSortBtnClickedtriki();
    // export to pdf excel
    void onpdfBtnClickedtriki();
    void onexcelBtnClickedtriki();
    void onGenerateStatisticsGraphBtnClickedtriki();
    void onSearchTextChangedtriki(const QString &text);
    void onGeneratePieChartBtnClickedtriki();
    void onPredictiveAnalysisBtnClickedtriki();
  //  void onChatMessageSenttriki();

    /*triki*/
    /*adem*/
    // CRUD operations
    void adem_onSubmitFormClicked();
    void adem_onresetFormClicked();
    void adem_onfetchDataTableBtnClicked();

    // Export functions
    void adem_onpdfBtnClicked();
    void adem_onexcelBtnClicked();
    void on_bt_generate_clicked();
    /*adem*/



    //                                                                  feres
    void onresetFormClickedferes();
    void onSubmitFormClickedferes();

    void onSearchTextChangedferes(const QString &searchText);
    void onFetchDataClickedferes();
    void onUpdateEmployerClickedferes(int row);
    void onDeleteEmployerClickedferes(int row);
   // void onSortButtonClickedferes();
    //void exportToPDFferes();
    void exportToExcelferes();
    void onStatsBtnClickedferes();

    //LIWA
    void onresetFormClickedLiwa();
    void onSubmitFormClickedLiwa();
    void onfetchDataTableBtnClickedLiwa();
    void onexcelBtnClickedLiwa();
    void onpdfBtnClickedLiwa();
    void onCalendrierBtnClicked();

    //moemen
    void on_stat_clickedmoemen();
    void onfetchDataTableBtnClickedmoemen();
    void onresetFormClickedmoemen();
    void onSubmitFormClickedmoemen();
    void onBoutiqueReportBtnClicked();
    void on_pdfBtn_clickedmoemen();


    // export to pdf excel

    void on_chercher_clickedmoemen();


    void on_excelBtn_clickedmoemen();



    void on_trier_activatedmoemen(int index);
    void setupValidatorsmoemen() ;



// Déjà présent


private:
    bool isUpdatingferes;
    int updatingRowferes;
    void resetFormferes();
    void initializeDataTableferes();
    void setupStatsPageferes();
    int countByStatusferes(const QString &status);
    QMap<QString, int> countByColumnferes(int column);
    QMap<QString, int> countByYearferes(int dateColumn);
    void addStatWidgetferes(QVBoxLayout *layout, const QString &label, int value, int total);
    void addStatTitleferes(QVBoxLayout *layout, const QString &title);
    void addStatItemferes(QVBoxLayout *layout, const QString &label, int value, int total, const QString &color);
    QString getColorForCategoryferes(const QString &category);
    QByteArray dataferes;
    bool validateField(const QString& fieldName, const QString& value, int column);
    void updateDatabaseFromTable(int row);
    void setupStatsPage();
    int countByStatus(const QString& status);
    void addStatWidget(QVBoxLayout *layout, const QString &label, int value, int total);
SMSManager* m_smsManager;
double calculerMontantLoyer();
    // Membres privés
    Ui::MainWindow *ui;
    SMSManager *smsManager;  // Changé de AdvancedSMSManager à SMSManager
    bool menuExpanded;
    bool isMaximized;
    QWidget *popupNotificationContainer;
    QWidget *leftMenu;
    QWidget *centerMenuContainer;
    QWidget *statsPage = nullptr;
    QString convertPdfToImageIfNeeded(const QString &fileName);
    QString performOCR(const QString &imagePath);
    QMap<QString, QString> extractProfessionalData(const QString &text);
    void showConfirmationDialog(const QMap<QString, QString> &data);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void applySearchFilter(const QString &text);
    void onCalendrierClicked();
    void loadEventsForDate(const QDate &date);
    void highlightEventDates();
    void showPastEventsLiwa();
    void on_showPastEventsButton_clickedLiwa();
    void showEventHistoryLiwa();
    void on_Historic_clicked();
    void showEventLiwa(QShowEvent *event);
    void on_btnShowStatistics_clickedLiwa();

};

#endif // MAINWINDOW_H

