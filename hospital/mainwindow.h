#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTableView>
#include <QSqlTableModel>
#include <QDialog>
#include <QFormLayout>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QSqlQuery>
#include <QDateTime>
#include <QUuid>

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override=default;

    //页面控件
    QStackedWidget* m_stacked;
    //页面0登录页
    QWidget* pageLogin;
    QLineEdit* editUser;
    QLineEdit* editPwd;
    //页面1主菜单
    QWidget* pageHome;
    QPushButton* btnPatientManage;
    //页面2患者管理
    QWidget* pagePatient;
    QLineEdit* editSearch;
    QPushButton* btnSearch;
    QPushButton* btnAdd;
    QPushButton* btnDel;
    QPushButton* btnModify;
    QPushButton* btnBackHome;
    QTableView* tableViewPatient;
    QSqlTableModel* m_patientModel;
    QLabel* labelAuthor; //底部学号姓名

    //编辑患者对话框
    QDialog* dlgEditPatient;
    QLineEdit* editPId;
    QLineEdit* editPName;
    QLineEdit* editIdCard;
    QComboBox* comboSex;
    QDateEdit* editDob;
    QDoubleSpinBox* spinHeight;
    QDoubleSpinBox* spinWeight;
    QLineEdit* editMobile;
    bool m_isAddMode; //true新增 false修改
    QString m_currentEditId;

    void buildLoginPage();
    void buildHomePage();
    void buildPatientPage();
    void buildEditDialog();
    void refreshPatientTable();

private slots:
    void slotLogin();
    void slotGoHome();
    void slotOpenPatientManage();
    void slotPatientSearch();
    void slotPatientAdd();
    void slotPatientDel();
    void slotPatientModify();
    void slotSavePatientEdit();
    void slotCancelPatientEdit();
};
#endif // MAINWINDOW_H

