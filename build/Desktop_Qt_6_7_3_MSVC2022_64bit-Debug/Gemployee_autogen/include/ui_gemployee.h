/********************************************************************************
** Form generated from reading UI file 'gemployee.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GEMPLOYEE_H
#define UI_GEMPLOYEE_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Gemployee
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QHBoxLayout *horizontalLayout_2;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout_4;
    QFrame *menu;
    QVBoxLayout *verticalLayout_sideMenu;
    QLabel *label_8;
    QSpacerItem *topSpacer;
    QPushButton *projectButton;
    QPushButton *clientsButton;
    QPushButton *employeesButton;
    QPushButton *constructionSiteButton;
    QPushButton *resourcesButton;
    QPushButton *providersButton;
    QSpacerItem *middleSpacer;
    QPushButton *logoutButton;
    QVBoxLayout *verticalLayout_main;
    QWidget *widget_3;
    QHBoxLayout *horizontalLayout_top;
    QSpacerItem *horizontalSpacer_top;
    QLabel *logoLabel;
    QStackedWidget *stackedWidget_2;
    QWidget *employeesPage;
    QGridLayout *gridLayout;
    QWidget *employeeFormWidget;
    QGridLayout *gridLayout_3;
    QWidget *widget_5;
    QVBoxLayout *verticalLayout;
    QLabel *img;
    QWidget *widget_6;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *pushButton;
    QWidget *widget_4;
    QGridLayout *gridLayout_2;
    QLabel *label_6;
    QLineEdit *leRole;
    QLabel *label_14;
    QLabel *label;
    QLabel *label_7;
    QLabel *label_3;
    QLineEdit *leEmail;
    QLineEdit *leNom;
    QLineEdit *leSalaire;
    QLineEdit *leCin;
    QLineEdit *leReponse;
    QLineEdit *leTel;
    QLabel *label_4;
    QComboBox *leQuestion;
    QLabel *label_5;
    QLabel *label_2;
    QLabel *label_15;
    QLineEdit *lePrenom;
    QPushButton *confirmButton_3;
    QWidget *widget_7;
    QHBoxLayout *horizontalLayout_employeeTop;
    QLineEdit *leSearch;
    QPushButton *sortButton;
    QPushButton *pdfButton;
    QPushButton *statButton;
    QTableView *employeeList;
    QWidget *stats;
    QVBoxLayout *verticalLayout_3;
    QPushButton *pushButton_2;
    QWidget *chartContainer;
    QWidget *page_2;
    QHBoxLayout *horizontalLayout_6;
    QWidget *widget;
    QGridLayout *gridLayout_4;
    QWidget *widget_8;
    QHBoxLayout *horizontalLayout_5;
    QWidget *widget_9;
    QGridLayout *gridLayout_5;
    QLabel *label_11;
    QStackedWidget *stackedWidget_10;
    QWidget *page1;
    QGridLayout *gridLayout_8;
    QWidget *widget_12;
    QHBoxLayout *horizontalLayout_7;
    QLabel *emailIcon;
    QLineEdit *leEmail_2;
    QWidget *widget_14;
    QVBoxLayout *verticalLayout_5;
    QLabel *label_9;
    QLabel *label_10;
    QWidget *widget_11;
    QGridLayout *gridLayout_6;
    QPushButton *forgot;
    QPushButton *login;
    QWidget *widget_13;
    QHBoxLayout *horizontalLayout_8;
    QLabel *mdpIcon;
    QLineEdit *leMdp;
    QPushButton *pushButton_3;
    QWidget *page2;
    QVBoxLayout *verticalLayout_4;
    QWidget *widget_16;
    QVBoxLayout *verticalLayout_6;
    QLabel *label_12;
    QLabel *label_13;
    QWidget *widget_17;
    QHBoxLayout *horizontalLayout_12;
    QLabel *emailIcon_2;
    QLineEdit *leEmail_3;
    QWidget *widget_15;
    QHBoxLayout *horizontalLayout_11;
    QLabel *cinIcon;
    QLineEdit *leCin_2;
    QWidget *widget_18;
    QHBoxLayout *horizontalLayout_13;
    QLabel *telIcon;
    QLineEdit *leTel_2;
    QWidget *widget_19;
    QGridLayout *gridLayout_7;
    QPushButton *login_2;

    void setupUi(QMainWindow *Gemployee)
    {
        if (Gemployee->objectName().isEmpty())
            Gemployee->setObjectName("Gemployee");
        Gemployee->resize(1485, 835);
        Gemployee->setStyleSheet(QString::fromUtf8("\n"
"QMainWindow, QWidget#centralwidget {\n"
"    background-color: white;\n"
"}\n"
"#menu {\n"
"    background-color: #6D6D6D;\n"
"}\n"
"#menu QPushButton {\n"
"    font-family: sans-serif;\n"
"    border: none;\n"
"    font-size: 16px;\n"
"    background-color: transparent;\n"
"    min-height: 80px;\n"
"    color: #ffffe7;\n"
"    text-align: left;\n"
"    padding-left: 100px;\n"
"}\n"
"#menu QPushButton:hover {\n"
"    background-color: #787878;\n"
"}\n"
"QLineEdit {\n"
"    font-family: \"Segoe UI\", \"Arial\", sans-serif;\n"
"    font-size: 14px;\n"
"    border: 2px solid #d1d1d1;\n"
"    border-radius: 6px;\n"
"    padding: 3px;\n"
"    background-color: #f7f7f7;\n"
"    selection-background-color: #3498db;\n"
"    color: #333;\n"
"}\n"
"QLineEdit:hover {\n"
"    border: 2px solid #b0b0b0;\n"
"}\n"
"QLineEdit:focus {\n"
"    border: 2px solid #FFB43E;\n"
"    background-color: #ffffff;\n"
"}\n"
"QLabel#img {\n"
"    border: 3px solid #FFB43E;\n"
"    border-radius: 10px;\n"
"    background-color: #F8F8F8"
                        ";\n"
"    color: #6D6D6D;\n"
"    qproperty-alignment: AlignCenter;\n"
"    min-width: 130px;\n"
"    min-height: 170px;\n"
"    padding: 5px;\n"
"}\n"
"/* QTableView Styles */\n"
"QTableView {\n"
"    gridline-color: #d1d1d1;\n"
"    font-size: 14px;\n"
"    color: #6D6D6D;\n"
"    background-color: #f7f7f7;\n"
"}\n"
"QHeaderView::section {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    padding: 4px;\n"
"}\n"
"QTableView::item:selected {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"}\n"
"   "));
        centralwidget = new QWidget(Gemployee);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        page = new QWidget();
        page->setObjectName("page");
        horizontalLayout_2 = new QHBoxLayout(page);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        widget_2 = new QWidget(page);
        widget_2->setObjectName("widget_2");
        horizontalLayout_4 = new QHBoxLayout(widget_2);
        horizontalLayout_4->setSpacing(0);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        menu = new QFrame(widget_2);
        menu->setObjectName("menu");
        menu->setMinimumSize(QSize(300, 0));
        menu->setMaximumSize(QSize(300, 16777215));
        menu->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        menu->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"	box-sizing: border-box;	\n"
"	font-family: sans-serif;\n"
"	border: none;\n"
"	font-size:16px;\n"
"	background-color: transparent;\n"
"	min-height: 80;\n"
"	color:#ffffe7;\n"
"	text-align: left;\n"
"	padding-left:100px;\n"
"}\n"
"\n"
"QPushButton:hover{\n"
"	background-color: #787878;\n"
"}\n"
"\n"
"QPushButton:focus{\n"
"	outline: none; \n"
"	border: none;\n"
"}"));
        verticalLayout_sideMenu = new QVBoxLayout(menu);
        verticalLayout_sideMenu->setSpacing(0);
        verticalLayout_sideMenu->setObjectName("verticalLayout_sideMenu");
        verticalLayout_sideMenu->setContentsMargins(0, 0, 0, 0);
        label_8 = new QLabel(menu);
        label_8->setObjectName("label_8");
        label_8->setMinimumSize(QSize(100, 100));
        label_8->setMaximumSize(QSize(100, 100));
        label_8->setPixmap(QPixmap(QString::fromUtf8(":/icons/Assets/logo.png")));
        label_8->setScaledContents(true);

        verticalLayout_sideMenu->addWidget(label_8);

        topSpacer = new QSpacerItem(0, 0, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_sideMenu->addItem(topSpacer);

        projectButton = new QPushButton(menu);
        projectButton->setObjectName("projectButton");
        projectButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Assets/projectlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        projectButton->setIcon(icon);
        projectButton->setIconSize(QSize(25, 25));

        verticalLayout_sideMenu->addWidget(projectButton);

        clientsButton = new QPushButton(menu);
        clientsButton->setObjectName("clientsButton");
        clientsButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icons/Assets/clientslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        clientsButton->setIcon(icon1);
        clientsButton->setIconSize(QSize(25, 25));

        verticalLayout_sideMenu->addWidget(clientsButton);

        employeesButton = new QPushButton(menu);
        employeesButton->setObjectName("employeesButton");
        employeesButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/icons/Assets/employeeslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        employeesButton->setIcon(icon2);
        employeesButton->setIconSize(QSize(25, 25));

        verticalLayout_sideMenu->addWidget(employeesButton);

        constructionSiteButton = new QPushButton(menu);
        constructionSiteButton->setObjectName("constructionSiteButton");
        constructionSiteButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/icons/Assets/planlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        constructionSiteButton->setIcon(icon3);
        constructionSiteButton->setIconSize(QSize(25, 25));

        verticalLayout_sideMenu->addWidget(constructionSiteButton);

        resourcesButton = new QPushButton(menu);
        resourcesButton->setObjectName("resourcesButton");
        resourcesButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/icons/Assets/ressourceslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        resourcesButton->setIcon(icon4);
        resourcesButton->setIconSize(QSize(25, 25));

        verticalLayout_sideMenu->addWidget(resourcesButton);

        providersButton = new QPushButton(menu);
        providersButton->setObjectName("providersButton");
        providersButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/icons/Assets/providerlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        providersButton->setIcon(icon5);
        providersButton->setIconSize(QSize(25, 25));

        verticalLayout_sideMenu->addWidget(providersButton);

        middleSpacer = new QSpacerItem(0, 0, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_sideMenu->addItem(middleSpacer);

        logoutButton = new QPushButton(menu);
        logoutButton->setObjectName("logoutButton");
        logoutButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/icons/Assets/logoutlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        logoutButton->setIcon(icon6);
        logoutButton->setIconSize(QSize(25, 25));

        verticalLayout_sideMenu->addWidget(logoutButton);


        horizontalLayout_4->addWidget(menu);

        verticalLayout_main = new QVBoxLayout();
        verticalLayout_main->setObjectName("verticalLayout_main");
        widget_3 = new QWidget(widget_2);
        widget_3->setObjectName("widget_3");
        widget_3->setMaximumSize(QSize(16777215, 100));
        horizontalLayout_top = new QHBoxLayout(widget_3);
        horizontalLayout_top->setObjectName("horizontalLayout_top");
        horizontalSpacer_top = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_top->addItem(horizontalSpacer_top);

        logoLabel = new QLabel(widget_3);
        logoLabel->setObjectName("logoLabel");
        logoLabel->setMinimumSize(QSize(100, 100));
        logoLabel->setPixmap(QPixmap(QString::fromUtf8(":/images/your_logo.png")));

        horizontalLayout_top->addWidget(logoLabel);


        verticalLayout_main->addWidget(widget_3);

        stackedWidget_2 = new QStackedWidget(widget_2);
        stackedWidget_2->setObjectName("stackedWidget_2");
        stackedWidget_2->setMinimumSize(QSize(0, 720));
        employeesPage = new QWidget();
        employeesPage->setObjectName("employeesPage");
        gridLayout = new QGridLayout(employeesPage);
        gridLayout->setObjectName("gridLayout");
        employeeFormWidget = new QWidget(employeesPage);
        employeeFormWidget->setObjectName("employeeFormWidget");
        employeeFormWidget->setMinimumSize(QSize(0, 254));
        employeeFormWidget->setMaximumSize(QSize(900, 300));
        employeeFormWidget->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        gridLayout_3 = new QGridLayout(employeeFormWidget);
        gridLayout_3->setObjectName("gridLayout_3");
        widget_5 = new QWidget(employeeFormWidget);
        widget_5->setObjectName("widget_5");
        verticalLayout = new QVBoxLayout(widget_5);
        verticalLayout->setObjectName("verticalLayout");
        img = new QLabel(widget_5);
        img->setObjectName("img");
        img->setMinimumSize(QSize(146, 186));
        img->setMaximumSize(QSize(152, 150));

        verticalLayout->addWidget(img);

        widget_6 = new QWidget(widget_5);
        widget_6->setObjectName("widget_6");
        widget_6->setMinimumSize(QSize(0, 70));
        widget_6->setMaximumSize(QSize(16777215, 50));
        horizontalLayout_3 = new QHBoxLayout(widget_6);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        pushButton = new QPushButton(widget_6);
        pushButton->setObjectName("pushButton");
        pushButton->setMaximumSize(QSize(40, 40));
        pushButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        pushButton->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        pushButton->setStyleSheet(QString::fromUtf8("background-color: none;\n"
"border: none;"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/icons/Assets/image.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton->setIcon(icon7);
        pushButton->setIconSize(QSize(40, 40));

        horizontalLayout_3->addWidget(pushButton);


        verticalLayout->addWidget(widget_6);


        gridLayout_3->addWidget(widget_5, 2, 1, 1, 1);

        widget_4 = new QWidget(employeeFormWidget);
        widget_4->setObjectName("widget_4");
        widget_4->setMinimumSize(QSize(582, 242));
        widget_4->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    font-family: sans-serif;\n"
"    font-size: 16px;\n"
"    color: #333;\n"
"}"));
        gridLayout_2 = new QGridLayout(widget_4);
        gridLayout_2->setObjectName("gridLayout_2");
        label_6 = new QLabel(widget_4);
        label_6->setObjectName("label_6");

        gridLayout_2->addWidget(label_6, 4, 1, 1, 1);

        leRole = new QLineEdit(widget_4);
        leRole->setObjectName("leRole");
        leRole->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leRole, 1, 1, 1, 1);

        label_14 = new QLabel(widget_4);
        label_14->setObjectName("label_14");

        gridLayout_2->addWidget(label_14, 6, 1, 1, 1);

        label = new QLabel(widget_4);
        label->setObjectName("label");

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        label_7 = new QLabel(widget_4);
        label_7->setObjectName("label_7");

        gridLayout_2->addWidget(label_7, 2, 1, 1, 1);

        label_3 = new QLabel(widget_4);
        label_3->setObjectName("label_3");

        gridLayout_2->addWidget(label_3, 2, 0, 1, 1);

        leEmail = new QLineEdit(widget_4);
        leEmail->setObjectName("leEmail");
        leEmail->setMinimumSize(QSize(0, 31));
        leEmail->setStyleSheet(QString::fromUtf8(""));

        gridLayout_2->addWidget(leEmail, 7, 0, 1, 1);

        leNom = new QLineEdit(widget_4);
        leNom->setObjectName("leNom");
        leNom->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leNom, 3, 0, 1, 1);

        leSalaire = new QLineEdit(widget_4);
        leSalaire->setObjectName("leSalaire");
        leSalaire->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leSalaire, 3, 1, 1, 1);

        leCin = new QLineEdit(widget_4);
        leCin->setObjectName("leCin");
        leCin->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leCin, 1, 0, 1, 1);

        leReponse = new QLineEdit(widget_4);
        leReponse->setObjectName("leReponse");
        leReponse->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leReponse, 1, 2, 1, 1);

        leTel = new QLineEdit(widget_4);
        leTel->setObjectName("leTel");
        leTel->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leTel, 5, 1, 1, 1);

        label_4 = new QLabel(widget_4);
        label_4->setObjectName("label_4");

        gridLayout_2->addWidget(label_4, 4, 0, 1, 1);

        leQuestion = new QComboBox(widget_4);
        leQuestion->setObjectName("leQuestion");
        leQuestion->setStyleSheet(QString::fromUtf8("QComboBox {\n"
"    font-family: \"Segoe UI\", \"Arial\", sans-serif;\n"
"    font-size: 14px;\n"
"    border: 2px solid #d1d1d1;\n"
"    border-radius: 6px;\n"
"    padding: 3px;\n"
"    background-color: #f7f7f7;\n"
"    selection-background-color: #3498db; \n"
"    color: #333;\n"
"    transition: border-color 0.3s ease-in-out;\n"
"}\n"
"\n"
"QComboBox::drop-down {\n"
"        border: none;\n"
"        background: transparent; \n"
"        width: 20px;\n"
"    }\n"
"\n"
"    QComboBox::down-arrow {\n"
"        image: url(:/icons/Assets/arrow-down.png); \n"
"        width: 12px;\n"
"        height: 12px;\n"
"    }\n"
"\n"
"QComboBox:hover {\n"
"    border: 2px solid #b0b0b0;\n"
"}\n"
"\n"
"\n"
"QComboBox:focus {\n"
"    border: 2px solid #FFB43E;\n"
"    background-color: #ffffff;\n"
"}\n"
"\n"
""));

        gridLayout_2->addWidget(leQuestion, 7, 1, 1, 1);

        label_5 = new QLabel(widget_4);
        label_5->setObjectName("label_5");

        gridLayout_2->addWidget(label_5, 6, 0, 1, 1);

        label_2 = new QLabel(widget_4);
        label_2->setObjectName("label_2");

        gridLayout_2->addWidget(label_2, 0, 1, 1, 1);

        label_15 = new QLabel(widget_4);
        label_15->setObjectName("label_15");

        gridLayout_2->addWidget(label_15, 0, 2, 1, 1);

        lePrenom = new QLineEdit(widget_4);
        lePrenom->setObjectName("lePrenom");
        lePrenom->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(lePrenom, 5, 0, 1, 1);

        confirmButton_3 = new QPushButton(widget_4);
        confirmButton_3->setObjectName("confirmButton_3");
        confirmButton_3->setMinimumSize(QSize(0, 39));
        confirmButton_3->setMaximumSize(QSize(150, 16777215));
        confirmButton_3->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        confirmButton_3->setStyleSheet(QString::fromUtf8("QPushButton#confirmButton_3 {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    font: bold 14px \"Segoe UI\";\n"
"    border-radius: 8px;\n"
"    padding: 8px 16px;\n"
"    outline: none;\n"
"}\n"
"\n"
"QPushButton#confirmButton_3:hover {\n"
"    background-color: #E69A2D;\n"
"    border-color: #D68926;\n"
"}\n"
"\n"
"QPushButton#confirmButton_3:pressed {\n"
"    background-color: #D68926;\n"
"    border-color: #B57420;\n"
"    padding-top: 10px; /* Slight press effect */\n"
"}\n"
"\n"
"QPushButton#confirmButton_3:disabled {\n"
"    background-color: #B0B0B0;\n"
"    border-color: #909090;\n"
"    color: #F0F0F0;\n"
"}\n"
""));

        gridLayout_2->addWidget(confirmButton_3, 3, 2, 1, 1);


        gridLayout_3->addWidget(widget_4, 2, 0, 1, 1);


        gridLayout->addWidget(employeeFormWidget, 2, 0, 1, 1);

        widget_7 = new QWidget(employeesPage);
        widget_7->setObjectName("widget_7");
        widget_7->setMinimumSize(QSize(0, 60));
        widget_7->setMaximumSize(QSize(580, 47));
        horizontalLayout_employeeTop = new QHBoxLayout(widget_7);
        horizontalLayout_employeeTop->setObjectName("horizontalLayout_employeeTop");
        leSearch = new QLineEdit(widget_7);
        leSearch->setObjectName("leSearch");
        leSearch->setMaximumSize(QSize(16777215, 30));

        horizontalLayout_employeeTop->addWidget(leSearch);

        sortButton = new QPushButton(widget_7);
        sortButton->setObjectName("sortButton");
        sortButton->setMinimumSize(QSize(50, 50));
        sortButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        sortButton->setStyleSheet(QString::fromUtf8("background-color:none;\n"
"border:none"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/icons/Assets/sort.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        sortButton->setIcon(icon8);
        sortButton->setIconSize(QSize(40, 40));

        horizontalLayout_employeeTop->addWidget(sortButton);

        pdfButton = new QPushButton(widget_7);
        pdfButton->setObjectName("pdfButton");
        pdfButton->setMinimumSize(QSize(50, 50));
        pdfButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        pdfButton->setStyleSheet(QString::fromUtf8("background-color:none;\n"
"border:none"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/icons/Assets/pdf.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pdfButton->setIcon(icon9);
        pdfButton->setIconSize(QSize(40, 40));

        horizontalLayout_employeeTop->addWidget(pdfButton);

        statButton = new QPushButton(widget_7);
        statButton->setObjectName("statButton");
        statButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        statButton->setStyleSheet(QString::fromUtf8("margin-top:5px;\n"
"background-color:none;\n"
"border:none"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/icons/Assets/chart.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        statButton->setIcon(icon10);
        statButton->setIconSize(QSize(40, 40));

        horizontalLayout_employeeTop->addWidget(statButton);


        gridLayout->addWidget(widget_7, 0, 0, 1, 1);

        employeeList = new QTableView(employeesPage);
        employeeList->setObjectName("employeeList");
        employeeList->setMinimumSize(QSize(750, 364));
        employeeList->setMaximumSize(QSize(1000, 350));
        employeeList->viewport()->setProperty("cursor", QVariant(QCursor(Qt::CursorShape::PointingHandCursor)));

        gridLayout->addWidget(employeeList, 1, 0, 1, 1);

        stackedWidget_2->addWidget(employeesPage);
        stats = new QWidget();
        stats->setObjectName("stats");
        verticalLayout_3 = new QVBoxLayout(stats);
        verticalLayout_3->setObjectName("verticalLayout_3");
        pushButton_2 = new QPushButton(stats);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setMaximumSize(QSize(50, 16777215));
        pushButton_2->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        pushButton_2->setStyleSheet(QString::fromUtf8("text-align:left;\n"
"background-color:none;\n"
"border:none;\n"
""));
        QIcon icon11;
        icon11.addFile(QString::fromUtf8(":/icons/Assets/back.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_2->setIcon(icon11);
        pushButton_2->setIconSize(QSize(40, 40));

        verticalLayout_3->addWidget(pushButton_2);

        chartContainer = new QWidget(stats);
        chartContainer->setObjectName("chartContainer");

        verticalLayout_3->addWidget(chartContainer);

        stackedWidget_2->addWidget(stats);

        verticalLayout_main->addWidget(stackedWidget_2);


        horizontalLayout_4->addLayout(verticalLayout_main);


        horizontalLayout_2->addWidget(widget_2);

        stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        horizontalLayout_6 = new QHBoxLayout(page_2);
        horizontalLayout_6->setSpacing(0);
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        widget = new QWidget(page_2);
        widget->setObjectName("widget");
        widget->setStyleSheet(QString::fromUtf8("#widget{\n"
"	background: #e5e5e5;\n"
"}\n"
""));
        gridLayout_4 = new QGridLayout(widget);
        gridLayout_4->setSpacing(0);
        gridLayout_4->setObjectName("gridLayout_4");
        gridLayout_4->setContentsMargins(0, 0, 0, 0);
        widget_8 = new QWidget(widget);
        widget_8->setObjectName("widget_8");
        widget_8->setMinimumSize(QSize(400, 300));
        widget_8->setMaximumSize(QSize(800, 500));
        widget_8->setStyleSheet(QString::fromUtf8("#widget_8{\n"
"	background-color: #ffffff;  \n"
"    border-radius: 16px;  \n"
"    padding: 15px;\n"
"}\n"
""));
        horizontalLayout_5 = new QHBoxLayout(widget_8);
        horizontalLayout_5->setSpacing(0);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        widget_9 = new QWidget(widget_8);
        widget_9->setObjectName("widget_9");
        widget_9->setMinimumSize(QSize(300, 0));
        widget_9->setStyleSheet(QString::fromUtf8("#widget_9{\n"
"	border-image: url(:/icons/Assets/bg-yellow.png) 0 0 0 0 stretch stretch;\n"
"\n"
"	background-repeat: no-repeat;\n"
"   background-position: center;\n"
"	background-origin: content;\n"
"   background-attachment: fixed;\n"
"	border-top-left-radius: 16px;\n"
"   border-top-right-radius: 0;\n"
"   border-bottom-left-radius: 15px;\n"
"   border-bottom-right-radius: 0px;\n"
"}"));
        gridLayout_5 = new QGridLayout(widget_9);
        gridLayout_5->setObjectName("gridLayout_5");
        label_11 = new QLabel(widget_9);
        label_11->setObjectName("label_11");
        label_11->setMaximumSize(QSize(270, 269));
        label_11->setPixmap(QPixmap(QString::fromUtf8(":/icons/Assets/logo.png")));
        label_11->setScaledContents(true);

        gridLayout_5->addWidget(label_11, 0, 0, 1, 1);


        horizontalLayout_5->addWidget(widget_9);

        stackedWidget_10 = new QStackedWidget(widget_8);
        stackedWidget_10->setObjectName("stackedWidget_10");
        QFont font;
        font.setFamilies({QString::fromUtf8("Sans Serif Collection")});
        stackedWidget_10->setFont(font);
        stackedWidget_10->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"    border: none;\n"
"    border-bottom: 2px solid black;\n"
"    background: #f8f8f8;\n"
"    padding: 4px;\n"
"	padding-left: 36px;\n"
"    font-size: 14px;\n"
"    color: #333;\n"
"    border-radius: 0px; \n"
"	 background: #fff;\n"
"\n"
"}\n"
"\n"
"QLineEdit:focus {\n"
"    border-bottom: 2px solid #fdbb3d;\n"
"}\n"
""));
        page1 = new QWidget();
        page1->setObjectName("page1");
        page1->setStyleSheet(QString::fromUtf8("#page1{\n"
"	background: transparent;\n"
"}"));
        gridLayout_8 = new QGridLayout(page1);
        gridLayout_8->setObjectName("gridLayout_8");
        widget_12 = new QWidget(page1);
        widget_12->setObjectName("widget_12");
        widget_12->setMaximumSize(QSize(16777215, 60));
        horizontalLayout_7 = new QHBoxLayout(widget_12);
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        horizontalLayout_7->setContentsMargins(8, 0, 8, 0);
        emailIcon = new QLabel(widget_12);
        emailIcon->setObjectName("emailIcon");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(emailIcon->sizePolicy().hasHeightForWidth());
        emailIcon->setSizePolicy(sizePolicy);
        emailIcon->setMinimumSize(QSize(20, 20));
        emailIcon->setMaximumSize(QSize(24, 24));
        emailIcon->setPixmap(QPixmap(QString::fromUtf8(":/icons/Assets/user.png")));
        emailIcon->setScaledContents(true);

        horizontalLayout_7->addWidget(emailIcon);

        leEmail_2 = new QLineEdit(widget_12);
        leEmail_2->setObjectName("leEmail_2");
        leEmail_2->setMinimumSize(QSize(0, 40));
        leEmail_2->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_7->addWidget(leEmail_2);


        gridLayout_8->addWidget(widget_12, 1, 0, 1, 1);

        widget_14 = new QWidget(page1);
        widget_14->setObjectName("widget_14");
        widget_14->setMaximumSize(QSize(16777215, 80));
        verticalLayout_5 = new QVBoxLayout(widget_14);
        verticalLayout_5->setObjectName("verticalLayout_5");
        label_9 = new QLabel(widget_14);
        label_9->setObjectName("label_9");
        label_9->setMaximumSize(QSize(16777215, 50));
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Sans Serif Collection")});
        font1.setWeight(QFont::DemiBold);
        label_9->setFont(font1);
        label_9->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    font-size: 28px;\n"
"    font-weight: 600;\n"
"    color: #222;\n"
"}"));
        label_9->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_5->addWidget(label_9);

        label_10 = new QLabel(widget_14);
        label_10->setObjectName("label_10");
        label_10->setMaximumSize(QSize(16777215, 30));
        label_10->setStyleSheet(QString::fromUtf8("QLabel {\n"
"   font-size: 14px;\n"
"   color: #777;\n"
"	text-align: center;\n"
"}"));
        label_10->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_5->addWidget(label_10);


        gridLayout_8->addWidget(widget_14, 0, 0, 1, 1);

        widget_11 = new QWidget(page1);
        widget_11->setObjectName("widget_11");
        widget_11->setMaximumSize(QSize(16777205, 80));
        gridLayout_6 = new QGridLayout(widget_11);
        gridLayout_6->setObjectName("gridLayout_6");
        forgot = new QPushButton(widget_11);
        forgot->setObjectName("forgot");
        forgot->setMaximumSize(QSize(200, 16777215));
        forgot->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        forgot->setStyleSheet(QString::fromUtf8("#forgot {\n"
"    background: none;\n"
"    border: none;\n"
"    color: blue;\n"
"    text-decoration: underline;\n"
"    cursor: pointer;\n"
"    padding: 0;\n"
"}\n"
"\n"
"#forgot:hover {\n"
"    color: darkblue;\n"
"}\n"
""));

        gridLayout_6->addWidget(forgot, 2, 0, 1, 1);

        login = new QPushButton(widget_11);
        login->setObjectName("login");
        login->setMaximumSize(QSize(200, 16777215));
        login->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        login->setStyleSheet(QString::fromUtf8("QPushButton#login {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    font: bold 14px \"Segoe UI\";\n"
"    border-radius: 8px;\n"
"    padding: 8px 16px;\n"
"    outline: none;\n"
"}\n"
"\n"
"QPushButton#login:hover {\n"
"    background-color: #E69A2D;\n"
"    border-color: #D68926;\n"
"}\n"
"\n"
"QPushButton#login:pressed {\n"
"    background-color: #D68926;\n"
"    border-color: #B57420;\n"
"    padding-top: 10px; \n"
"}\n"
"\n"
"QPushButton#login:disabled {\n"
"    background-color: #B0B0B0;\n"
"    border-color: #909090;\n"
"    color: #F0F0F0;\n"
"}\n"
""));

        gridLayout_6->addWidget(login, 0, 0, 1, 1);


        gridLayout_8->addWidget(widget_11, 3, 0, 1, 1);

        widget_13 = new QWidget(page1);
        widget_13->setObjectName("widget_13");
        widget_13->setMaximumSize(QSize(16777215, 60));
        horizontalLayout_8 = new QHBoxLayout(widget_13);
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName("horizontalLayout_8");
        horizontalLayout_8->setContentsMargins(8, 0, 8, 0);
        mdpIcon = new QLabel(widget_13);
        mdpIcon->setObjectName("mdpIcon");
        sizePolicy.setHeightForWidth(mdpIcon->sizePolicy().hasHeightForWidth());
        mdpIcon->setSizePolicy(sizePolicy);
        mdpIcon->setMinimumSize(QSize(20, 20));
        mdpIcon->setMaximumSize(QSize(24, 24));
        mdpIcon->setPixmap(QPixmap(QString::fromUtf8(":/icons/Assets/lock.png")));
        mdpIcon->setScaledContents(true);

        horizontalLayout_8->addWidget(mdpIcon);

        leMdp = new QLineEdit(widget_13);
        leMdp->setObjectName("leMdp");
        leMdp->setMinimumSize(QSize(0, 40));
        leMdp->setEchoMode(QLineEdit::EchoMode::Password);

        horizontalLayout_8->addWidget(leMdp);


        gridLayout_8->addWidget(widget_13, 2, 0, 1, 1);

        pushButton_3 = new QPushButton(page1);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        pushButton_3->setStyleSheet(QString::fromUtf8("margin-top:5px;\n"
"background-color:none;\n"
"border:none"));
        QIcon icon12;
        icon12.addFile(QString::fromUtf8(":/icons/Assets/faceId.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_3->setIcon(icon12);
        pushButton_3->setIconSize(QSize(50, 50));

        gridLayout_8->addWidget(pushButton_3, 0, 1, 1, 1);

        stackedWidget_10->addWidget(page1);
        page2 = new QWidget();
        page2->setObjectName("page2");
        page2->setStyleSheet(QString::fromUtf8("#page2{\n"
"	background: transparent;\n"
"}"));
        verticalLayout_4 = new QVBoxLayout(page2);
        verticalLayout_4->setObjectName("verticalLayout_4");
        widget_16 = new QWidget(page2);
        widget_16->setObjectName("widget_16");
        widget_16->setMaximumSize(QSize(16777215, 80));
        verticalLayout_6 = new QVBoxLayout(widget_16);
        verticalLayout_6->setObjectName("verticalLayout_6");
        label_12 = new QLabel(widget_16);
        label_12->setObjectName("label_12");
        label_12->setMaximumSize(QSize(16777215, 50));
        label_12->setFont(font1);
        label_12->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    font-size: 28px;\n"
"    font-weight: 600;\n"
"    color: #222;\n"
"}"));
        label_12->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_6->addWidget(label_12);

        label_13 = new QLabel(widget_16);
        label_13->setObjectName("label_13");
        label_13->setMaximumSize(QSize(16777215, 30));
        label_13->setStyleSheet(QString::fromUtf8("QLabel {\n"
"   font-size: 14px;\n"
"   color: #777;\n"
"	text-align: center;\n"
"}"));
        label_13->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_6->addWidget(label_13);


        verticalLayout_4->addWidget(widget_16);

        widget_17 = new QWidget(page2);
        widget_17->setObjectName("widget_17");
        widget_17->setMaximumSize(QSize(16777215, 60));
        horizontalLayout_12 = new QHBoxLayout(widget_17);
        horizontalLayout_12->setSpacing(6);
        horizontalLayout_12->setObjectName("horizontalLayout_12");
        horizontalLayout_12->setContentsMargins(8, 0, 8, 0);
        emailIcon_2 = new QLabel(widget_17);
        emailIcon_2->setObjectName("emailIcon_2");
        sizePolicy.setHeightForWidth(emailIcon_2->sizePolicy().hasHeightForWidth());
        emailIcon_2->setSizePolicy(sizePolicy);
        emailIcon_2->setMinimumSize(QSize(20, 20));
        emailIcon_2->setMaximumSize(QSize(24, 24));
        emailIcon_2->setPixmap(QPixmap(QString::fromUtf8(":/icons/Assets/user.png")));
        emailIcon_2->setScaledContents(true);

        horizontalLayout_12->addWidget(emailIcon_2);

        leEmail_3 = new QLineEdit(widget_17);
        leEmail_3->setObjectName("leEmail_3");
        leEmail_3->setMinimumSize(QSize(0, 40));
        leEmail_3->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_12->addWidget(leEmail_3);


        verticalLayout_4->addWidget(widget_17);

        widget_15 = new QWidget(page2);
        widget_15->setObjectName("widget_15");
        widget_15->setMaximumSize(QSize(16777215, 60));
        horizontalLayout_11 = new QHBoxLayout(widget_15);
        horizontalLayout_11->setSpacing(6);
        horizontalLayout_11->setObjectName("horizontalLayout_11");
        horizontalLayout_11->setContentsMargins(8, 0, 8, 0);
        cinIcon = new QLabel(widget_15);
        cinIcon->setObjectName("cinIcon");
        sizePolicy.setHeightForWidth(cinIcon->sizePolicy().hasHeightForWidth());
        cinIcon->setSizePolicy(sizePolicy);
        cinIcon->setMinimumSize(QSize(20, 20));
        cinIcon->setMaximumSize(QSize(24, 24));
        cinIcon->setPixmap(QPixmap(QString::fromUtf8(":/icons/Assets/cin.png")));
        cinIcon->setScaledContents(true);

        horizontalLayout_11->addWidget(cinIcon);

        leCin_2 = new QLineEdit(widget_15);
        leCin_2->setObjectName("leCin_2");
        leCin_2->setMinimumSize(QSize(0, 40));
        leCin_2->setEchoMode(QLineEdit::EchoMode::Password);

        horizontalLayout_11->addWidget(leCin_2);


        verticalLayout_4->addWidget(widget_15);

        widget_18 = new QWidget(page2);
        widget_18->setObjectName("widget_18");
        widget_18->setMaximumSize(QSize(16777215, 60));
        horizontalLayout_13 = new QHBoxLayout(widget_18);
        horizontalLayout_13->setSpacing(6);
        horizontalLayout_13->setObjectName("horizontalLayout_13");
        horizontalLayout_13->setContentsMargins(8, 0, 8, 0);
        telIcon = new QLabel(widget_18);
        telIcon->setObjectName("telIcon");
        sizePolicy.setHeightForWidth(telIcon->sizePolicy().hasHeightForWidth());
        telIcon->setSizePolicy(sizePolicy);
        telIcon->setMinimumSize(QSize(20, 20));
        telIcon->setMaximumSize(QSize(24, 24));
        telIcon->setPixmap(QPixmap(QString::fromUtf8(":/icons/Assets/tel.png")));
        telIcon->setScaledContents(true);

        horizontalLayout_13->addWidget(telIcon);

        leTel_2 = new QLineEdit(widget_18);
        leTel_2->setObjectName("leTel_2");
        leTel_2->setMinimumSize(QSize(0, 40));
        leTel_2->setEchoMode(QLineEdit::EchoMode::Password);

        horizontalLayout_13->addWidget(leTel_2);


        verticalLayout_4->addWidget(widget_18);

        widget_19 = new QWidget(page2);
        widget_19->setObjectName("widget_19");
        widget_19->setMaximumSize(QSize(16777205, 80));
        gridLayout_7 = new QGridLayout(widget_19);
        gridLayout_7->setObjectName("gridLayout_7");
        login_2 = new QPushButton(widget_19);
        login_2->setObjectName("login_2");
        login_2->setMaximumSize(QSize(200, 16777215));
        login_2->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        login_2->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    font: bold 14px \"Segoe UI\";\n"
"    border-radius: 8px;\n"
"    padding: 8px 16px;\n"
"    outline: none;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #E69A2D;\n"
"    border-color: #D68926;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #D68926;\n"
"    border-color: #B57420;\n"
"    padding-top: 10px; \n"
"}\n"
"\n"
"QPushButton:disabled {\n"
"    background-color: #B0B0B0;\n"
"    border-color: #909090;\n"
"    color: #F0F0F0;\n"
"}\n"
""));

        gridLayout_7->addWidget(login_2, 0, 0, 1, 1);


        verticalLayout_4->addWidget(widget_19);

        stackedWidget_10->addWidget(page2);

        horizontalLayout_5->addWidget(stackedWidget_10);


        gridLayout_4->addWidget(widget_8, 0, 0, 1, 1);


        horizontalLayout_6->addWidget(widget);

        stackedWidget->addWidget(page_2);

        horizontalLayout->addWidget(stackedWidget);

        Gemployee->setCentralWidget(centralwidget);
        QWidget::setTabOrder(leSearch, leCin);
        QWidget::setTabOrder(leCin, leNom);
        QWidget::setTabOrder(leNom, lePrenom);
        QWidget::setTabOrder(lePrenom, leEmail);
        QWidget::setTabOrder(leEmail, leRole);
        QWidget::setTabOrder(leRole, leSalaire);
        QWidget::setTabOrder(leSalaire, leTel);
        QWidget::setTabOrder(leTel, pushButton);
        QWidget::setTabOrder(pushButton, resourcesButton);
        QWidget::setTabOrder(resourcesButton, clientsButton);
        QWidget::setTabOrder(clientsButton, employeesButton);
        QWidget::setTabOrder(employeesButton, constructionSiteButton);
        QWidget::setTabOrder(constructionSiteButton, projectButton);
        QWidget::setTabOrder(projectButton, providersButton);
        QWidget::setTabOrder(providersButton, logoutButton);
        QWidget::setTabOrder(logoutButton, sortButton);
        QWidget::setTabOrder(sortButton, pdfButton);
        QWidget::setTabOrder(pdfButton, statButton);
        QWidget::setTabOrder(statButton, employeeList);
        QWidget::setTabOrder(employeeList, pushButton_2);
        QWidget::setTabOrder(pushButton_2, leEmail_2);
        QWidget::setTabOrder(leEmail_2, leMdp);
        QWidget::setTabOrder(leMdp, login);
        QWidget::setTabOrder(login, forgot);

        retranslateUi(Gemployee);

        stackedWidget->setCurrentIndex(0);
        stackedWidget_2->setCurrentIndex(0);
        stackedWidget_10->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Gemployee);
    } // setupUi

    void retranslateUi(QMainWindow *Gemployee)
    {
        Gemployee->setWindowTitle(QCoreApplication::translate("Gemployee", "Gemployee", nullptr));
        label_8->setText(QString());
        projectButton->setText(QCoreApplication::translate("Gemployee", "Projects", nullptr));
        clientsButton->setText(QCoreApplication::translate("Gemployee", "Clients", nullptr));
        employeesButton->setText(QCoreApplication::translate("Gemployee", "Employees", nullptr));
        constructionSiteButton->setText(QCoreApplication::translate("Gemployee", "Construction Site", nullptr));
        resourcesButton->setText(QCoreApplication::translate("Gemployee", "Resources", nullptr));
        providersButton->setText(QCoreApplication::translate("Gemployee", "Providers", nullptr));
        logoutButton->setText(QCoreApplication::translate("Gemployee", "Logout", nullptr));
        img->setText(QString());
        pushButton->setText(QString());
        label_6->setText(QCoreApplication::translate("Gemployee", "Tel", nullptr));
        label_14->setText(QCoreApplication::translate("Gemployee", "Question", nullptr));
        label->setText(QCoreApplication::translate("Gemployee", "Cin", nullptr));
        label_7->setText(QCoreApplication::translate("Gemployee", "Salaire", nullptr));
        label_3->setText(QCoreApplication::translate("Gemployee", "Nom", nullptr));
        label_4->setText(QCoreApplication::translate("Gemployee", "Prenom", nullptr));
        label_5->setText(QCoreApplication::translate("Gemployee", "Email", nullptr));
        label_2->setText(QCoreApplication::translate("Gemployee", "Poste", nullptr));
        label_15->setText(QCoreApplication::translate("Gemployee", "Reponse", nullptr));
        confirmButton_3->setText(QCoreApplication::translate("Gemployee", "Confirm", nullptr));
        leSearch->setPlaceholderText(QCoreApplication::translate("Gemployee", "Search Employees...", nullptr));
        sortButton->setText(QString());
        pdfButton->setText(QString());
        statButton->setText(QString());
        pushButton_2->setText(QString());
        label_11->setText(QString());
        emailIcon->setText(QString());
        leEmail_2->setPlaceholderText(QCoreApplication::translate("Gemployee", "Email", nullptr));
        label_9->setText(QCoreApplication::translate("Gemployee", "Bienvenue", nullptr));
        label_10->setText(QCoreApplication::translate("Gemployee", "Acc\303\251dez \303\240 votre espace", nullptr));
        forgot->setText(QCoreApplication::translate("Gemployee", "mot de passe oublier", nullptr));
        login->setText(QCoreApplication::translate("Gemployee", "Connecter", nullptr));
        mdpIcon->setText(QString());
        leMdp->setPlaceholderText(QCoreApplication::translate("Gemployee", "Mot de passe", nullptr));
        pushButton_3->setText(QString());
        label_12->setText(QCoreApplication::translate("Gemployee", "Bienvenue", nullptr));
        label_13->setText(QCoreApplication::translate("Gemployee", "Acc\303\251dez \303\240 votre espace", nullptr));
        emailIcon_2->setText(QString());
        leEmail_3->setPlaceholderText(QCoreApplication::translate("Gemployee", "Email", nullptr));
        cinIcon->setText(QString());
        leCin_2->setPlaceholderText(QCoreApplication::translate("Gemployee", "Mot de passe", nullptr));
        telIcon->setText(QString());
        leTel_2->setPlaceholderText(QCoreApplication::translate("Gemployee", "Mot de passe", nullptr));
        login_2->setText(QCoreApplication::translate("Gemployee", "Connecter", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Gemployee: public Ui_Gemployee {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GEMPLOYEE_H
