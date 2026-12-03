#include "MainWindow.h"
#include "DBHelper.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QDateTime>
#include <QUuid>
#include <QSqlError>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(800, 600);
    setWindowTitle("医院诊疗测试系统");

    // 尝试连接数据库，如果失败会直接弹窗提示
    if(!DBHelper::getInstance()->openDB()) {
        // 可在此处退出程序或禁用界面控件
    }

    m_stacked = new QStackedWidget(this);
    setCentralWidget(m_stacked);

    buildLoginPage();
    buildHomePage();
    buildPatientPage();
    buildEditDialog();

    m_stacked->addWidget(pageLogin);
    m_stacked->addWidget(pageHome);
    m_stacked->addWidget(pagePatient);
    m_stacked->setCurrentIndex(0); // 默认登录页面
}

// 构建登录页面
void MainWindow::buildLoginPage()
{
    // 1. 先创建页面和顶层布局
    pageLogin = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(pageLogin);
    lay->setSpacing(12);
    lay->addStretch(2);

    // 标题
    QLabel* title = new QLabel("欢迎使用诊疗测试系统");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 20pt; font-weight: bold;");
    lay->addWidget(title);

    // 用户行
    QHBoxLayout* layUser = new QHBoxLayout();
    layUser->addWidget(new QLabel("用户名："));
    editUser = new QLineEdit("admin");
    layUser->addWidget(editUser);
    lay->addLayout(layUser);

    // 密码行
    QHBoxLayout* layPwd = new QHBoxLayout();
    layPwd->addWidget(new QLabel("密　码："));
    editPwd = new QLineEdit("123456");
    editPwd->setEchoMode(QLineEdit::Password);
    layPwd->addWidget(editPwd);
    lay->addLayout(layPwd);

    // 按钮行
    QHBoxLayout* layBtn = new QHBoxLayout();
    QPushButton* btnReg = new QPushButton("注册");
    QPushButton* btnLogin = new QPushButton("登录");
    layBtn->addWidget(btnReg);
    layBtn->addWidget(btnLogin);
    lay->addLayout(layBtn);

    // 绑定信号，控件已经全部new完再connect
    connect(btnLogin, &QPushButton::clicked, this, &MainWindow::slotLogin);

    lay->addStretch(3);
    labelAuthor = new QLabel("开发者：黄梓镰，学号：2024414290213");
    labelAuthor->setAlignment(Qt::AlignCenter);
    lay->addWidget(labelAuthor);
}


// 构建主页菜单
void MainWindow::buildHomePage()
{
    pageHome = new QWidget();
    QVBoxLayout* vlay = new QVBoxLayout(pageHome);
    vlay->addStretch(2);
    QHBoxLayout* hlay = new QHBoxLayout();

    QPushButton* btnDept = new QPushButton("科室管理");
    QPushButton* btnDoc = new QPushButton("医生管理");
    btnPatientManage = new QPushButton("患者管理");
    btnDept->setFixedSize(120, 120);
    btnDoc->setFixedSize(120, 120);
    btnPatientManage->setFixedSize(120, 120);
    hlay->addWidget(btnDept);
    hlay->addWidget(btnDoc);
    hlay->addWidget(btnPatientManage);
    vlay->addLayout(hlay);
    vlay->addStretch(3);
    connect(btnPatientManage, &QPushButton::clicked, this, &MainWindow::slotOpenPatientManage);
}

void MainWindow::slotGoHome()
{
    m_stacked->setCurrentIndex(1);
}

void MainWindow::slotOpenPatientManage()
{
    refreshPatientTable();
    m_stacked->setCurrentIndex(2);
}

void MainWindow::buildPatientPage()
{
    pagePatient = new QWidget();
    QVBoxLayout* vMain = new QVBoxLayout(pagePatient);

    QHBoxLayout* topLay = new QHBoxLayout();
    btnBackHome = new QPushButton("< 返回");
    connect(btnBackHome, &QPushButton::clicked, this, &MainWindow::slotGoHome);
    editSearch = new QLineEdit();
    editSearch->setPlaceholderText("输入患者姓名查询");
    btnSearch = new QPushButton("查找");
    btnAdd = new QPushButton("添加");
    btnDel = new QPushButton("删除");
    btnModify = new QPushButton("修改");

    topLay->addWidget(btnBackHome);
    topLay->addWidget(editSearch);
    topLay->addWidget(btnSearch);
    topLay->addWidget(btnAdd);
    topLay->addWidget(btnDel);
    topLay->addWidget(btnModify);
    vMain->addLayout(topLay);

    tableViewPatient = new QTableView();
    vMain->addWidget(tableViewPatient);

    m_patientModel = new QSqlTableModel(this);
    m_patientModel->setTable("Patient");
    m_patientModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    tableViewPatient->setModel(m_patientModel);

    connect(btnSearch, &QPushButton::clicked, this, &MainWindow::slotPatientSearch);
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::slotPatientAdd);
    connect(btnDel, &QPushButton::clicked, this, &MainWindow::slotPatientDel);
    connect(btnModify, &QPushButton::clicked, this, &MainWindow::slotPatientModify);
}

void MainWindow::refreshPatientTable()
{
    m_patientModel->setFilter("");
    m_patientModel->select();
    tableViewPatient->resizeColumnsToContents();
}

void MainWindow::slotLogin()
{
    QString u = editUser->text().trimmed();
    QString p = editPwd->text().trimmed();
    if(u.isEmpty() || p.isEmpty()){
        QMessageBox::warning(this, "提示", "用户名密码不能为空");
        return;
    }
    QSqlQuery q;
    q.prepare("SELECT * FROM User WHERE USERNAME=? AND PASSWORD=?");
    q.addBindValue(u);
    q.addBindValue(p);
    if(q.exec() && q.next()){
        QMessageBox::information(this, "登录成功", "欢迎进入诊疗系统");
        m_stacked->setCurrentIndex(1);
    }else{
        QMessageBox::critical(this, "登录失败", "用户名或者密码错误！");
    }
}

void MainWindow::slotPatientSearch()
{
    QString kw = editSearch->text().trimmed();
    if(kw.isEmpty()){
        refreshPatientTable();
        return;
    }
    m_patientModel->setFilter(QString("NAME LIKE '%%%1%%'").arg(kw));
    bool ok = m_patientModel->select();
    if(!ok){
        QMessageBox::critical(this, "查询错误", m_patientModel->lastError().text());
    } else if(m_patientModel->rowCount() == 0){
        QMessageBox::information(this, "查询结果", "没有匹配患者记录");
    }
    tableViewPatient->resizeColumnsToContents();
}

void MainWindow::slotPatientDel()
{
    QModelIndex cur = tableViewPatient->currentIndex();
    if(!cur.isValid()){
        QMessageBox::warning(this, "提示", "请先选中要删除的一行");
        return;
    }
    auto ret = QMessageBox::question(this, "确认删除", "确定删除该患者记录吗？", QMessageBox::Yes | QMessageBox::No);
    if(ret != QMessageBox::Yes) return;

    m_patientModel->removeRow(cur.row());
    if(m_patientModel->submitAll()){
        QMessageBox::information(this, "完成", "删除成功");
        refreshPatientTable();
    }else{
        QMessageBox::critical(this, "删除失败", m_patientModel->lastError().text());
        m_patientModel->revertAll();
    }
}

void MainWindow::buildEditDialog()
{
    dlgEditPatient = new QDialog(this);
    dlgEditPatient->setWindowTitle("编辑患者信息");
    dlgEditPatient->setModal(true);
    QFormLayout* form = new QFormLayout(dlgEditPatient);

    editPId = new QLineEdit();
    editPName = new QLineEdit();
    editIdCard = new QLineEdit();
    comboSex = new QComboBox();
    comboSex->addItems({"女", "男"});
    editDob = new QDateEdit(QDate::fromString("2000-01-01", "yyyy-MM-dd"));
    editDob->setDisplayFormat("yyyy-MM-dd");
    spinHeight = new QDoubleSpinBox();
    spinHeight->setRange(0, 300);
    spinWeight = new QDoubleSpinBox();
    spinWeight->setRange(0, 300);
    editMobile = new QLineEdit();

    form->addRow("ID：", editPId);
    form->addRow("姓名：", editPName);
    form->addRow("身份证：", editIdCard);
    form->addRow("性别：", comboSex);
    form->addRow("出生日期：", editDob);
    form->addRow("身高：", spinHeight);
    form->addRow("体重：", spinWeight);
    form->addRow("手机号：", editMobile);

    QHBoxLayout* btnLay = new QHBoxLayout();
    QPushButton* btnSave = new QPushButton("保存");
    QPushButton* btnCancel = new QPushButton("取消");
    btnLay->addWidget(btnSave);
    btnLay->addWidget(btnCancel);
    form->addRow("", btnLay);

    connect(btnSave, &QPushButton::clicked, this, &MainWindow::slotSavePatientEdit);
    connect(btnCancel, &QPushButton::clicked, this, &MainWindow::slotCancelPatientEdit);
}

void MainWindow::slotPatientAdd()
{
    m_isAddMode = true;
    editPId->clear();
    editPId->setReadOnly(false);
    editPName->clear();
    editIdCard->clear();
    comboSex->setCurrentIndex(0);
    editDob->setDate(QDate(2000, 1, 1));
    spinHeight->setValue(0);
    spinWeight->setValue(0);
    editMobile->clear();
    dlgEditPatient->exec();
}

void MainWindow::slotPatientModify()
{
    QModelIndex cur = tableViewPatient->currentIndex();
    if(!cur.isValid()){
        QMessageBox::warning(this, "提示", "请选中一条记录");
        return;
    }
    int row = cur.row();
    m_isAddMode = false;
    m_currentEditId = m_patientModel->index(row, m_patientModel->fieldIndex("ID")).data().toString();
    editPId->setText(m_currentEditId);
    editPId->setReadOnly(false);
    editPName->setText(m_patientModel->index(row, m_patientModel->fieldIndex("NAME")).data().toString());
    editIdCard->setText(m_patientModel->index(row, m_patientModel->fieldIndex("ID_CARD")).data().toString());
    int sexVal = m_patientModel->index(row, m_patientModel->fieldIndex("SEX")).data().toInt();
    comboSex->setCurrentIndex(sexVal);
    QString dobStr = m_patientModel->index(row, m_patientModel->fieldIndex("DOB")).data().toString();
    editDob->setDate(QDate::fromString(dobStr, "yyyy-MM-dd"));

    spinHeight->setValue(m_patientModel->index(row, m_patientModel->fieldIndex("HEIGHT")).data().toDouble());
    spinWeight->setValue(m_patientModel->index(row, m_patientModel->fieldIndex("WEIGHT")).data().toDouble());
    editMobile->setText(m_patientModel->index(row, m_patientModel->fieldIndex("MOBILEPHONE")).data().toString());
    dlgEditPatient->exec();
}

void MainWindow::slotSavePatientEdit()
{
    QString id = editPId->text().trimmed();
    QString name = editPName->text().trimmed();
    if(id.isEmpty()){
        QMessageBox::warning(dlgEditPatient, "校验失败", "【ID】为必填字段！");
        return;
    }
    if(name.isEmpty()){
        QMessageBox::warning(dlgEditPatient, "校验失败", "【姓名】为必填字段！");
        return;
    }
    QSqlQuery q;
    QString now = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    int sex = comboSex->currentIndex();
    QString dob = editDob->date().toString("yyyy-MM-dd");
    double h = spinHeight->value();
    double w = spinWeight->value();
    QString idcard = editIdCard->text().trimmed();
    QString mobile = editMobile->text().trimmed();

    if(m_isAddMode){
        q.prepare(R"(INSERT INTO Patient(ID,ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, CREATEDTIMESTAMP)
        VALUES(?, ?, ?, ?, ?, ?, ?, ?, ?))");
        q.addBindValue(id);
        q.addBindValue(idcard);
        q.addBindValue(name);
        q.addBindValue(sex);
        q.addBindValue(dob);
        q.addBindValue(h);
        q.addBindValue(w);
        q.addBindValue(mobile);
        q.addBindValue(now);
    }else{
        q.prepare(R"(UPDATE Patient SET ID=?, ID_CARD=?, NAME=?, SEX=?, DOB=?, HEIGHT=?, WEIGHT=?, MOBILEPHONE=? WHERE ID=?)");
        q.addBindValue(id);
        q.addBindValue(idcard);
        q.addBindValue(name);
        q.addBindValue(sex);
        q.addBindValue(dob);
        q.addBindValue(h);
        q.addBindValue(w);
        q.addBindValue(mobile);
        q.addBindValue(m_currentEditId);
    }

    if(q.exec()){
        QMessageBox::information(dlgEditPatient, "成功", m_isAddMode ? "新增患者成功" : "修改患者成功");
        dlgEditPatient->accept();
        refreshPatientTable();
    }else{
        QMessageBox::critical(dlgEditPatient, "数据库错误", q.lastError().text());
    }
}

void MainWindow::slotCancelPatientEdit()
{
    dlgEditPatient->reject();
}
