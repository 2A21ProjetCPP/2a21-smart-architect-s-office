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
    QWidget *widget;
    QHBoxLayout *horizontalLayout_top;
    QSpacerItem *horizontalSpacer_top;
    QLabel *logoLabel;
    QStackedWidget *stackedWidget;
    QWidget *employeesPage;
    QGridLayout *gridLayout;
    QWidget *employeeFormWidget;
    QGridLayout *gridLayout_3;
    QWidget *widget_2;
    QGridLayout *gridLayout_2;
    QLabel *label_5;
    QLineEdit *leSalaire;
    QLabel *label_7;
    QLineEdit *leTel;
    QLineEdit *leEmail;
    QLabel *label_6;
    QLabel *label_4;
    QLineEdit *leNom;
    QLineEdit *leRole;
    QLabel *label_3;
    QLabel *label;
    QLabel *label_2;
    QPushButton *confirmButton_3;
    QLineEdit *lePrenom;
    QLineEdit *leCin;
    QWidget *widget_3;
    QVBoxLayout *verticalLayout;
    QLabel *img;
    QWidget *widget_4;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pushButton;
    QWidget *widget_5;
    QHBoxLayout *horizontalLayout_employeeTop;
    QLineEdit *leSearch;
    QPushButton *pdfButton;
    QPushButton *sortButton;
    QTableView *employeeList;
    QWidget *stats;

    void setupUi(QMainWindow *Gemployee)
    {
        if (Gemployee->objectName().isEmpty())
            Gemployee->setObjectName("Gemployee");
        Gemployee->resize(1477, 838);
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
        menu = new QFrame(centralwidget);
        menu->setObjectName("menu");
        menu->setMinimumSize(QSize(300, 0));
        menu->setMaximumSize(QSize(300, 16777215));
        menu->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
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


        horizontalLayout->addWidget(menu);

        verticalLayout_main = new QVBoxLayout();
        verticalLayout_main->setObjectName("verticalLayout_main");
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setMaximumSize(QSize(16777215, 100));
        horizontalLayout_top = new QHBoxLayout(widget);
        horizontalLayout_top->setObjectName("horizontalLayout_top");
        horizontalSpacer_top = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_top->addItem(horizontalSpacer_top);

        logoLabel = new QLabel(widget);
        logoLabel->setObjectName("logoLabel");
        logoLabel->setMinimumSize(QSize(100, 100));
        logoLabel->setPixmap(QPixmap(QString::fromUtf8(":/images/your_logo.png")));

        horizontalLayout_top->addWidget(logoLabel);


        verticalLayout_main->addWidget(widget);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setMinimumSize(QSize(0, 720));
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
        widget_2 = new QWidget(employeeFormWidget);
        widget_2->setObjectName("widget_2");
        widget_2->setMinimumSize(QSize(582, 242));
        widget_2->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    font-family: sans-serif;\n"
"    font-size: 16px;\n"
"    color: #333;\n"
"}"));
        gridLayout_2 = new QGridLayout(widget_2);
        gridLayout_2->setObjectName("gridLayout_2");
        label_5 = new QLabel(widget_2);
        label_5->setObjectName("label_5");

        gridLayout_2->addWidget(label_5, 6, 0, 1, 1);

        leSalaire = new QLineEdit(widget_2);
        leSalaire->setObjectName("leSalaire");
        leSalaire->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leSalaire, 3, 1, 1, 1);

        label_7 = new QLabel(widget_2);
        label_7->setObjectName("label_7");

        gridLayout_2->addWidget(label_7, 2, 1, 1, 1);

        leTel = new QLineEdit(widget_2);
        leTel->setObjectName("leTel");
        leTel->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leTel, 5, 1, 1, 1);

        leEmail = new QLineEdit(widget_2);
        leEmail->setObjectName("leEmail");
        leEmail->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leEmail, 7, 0, 1, 1);

        label_6 = new QLabel(widget_2);
        label_6->setObjectName("label_6");

        gridLayout_2->addWidget(label_6, 4, 1, 1, 1);

        label_4 = new QLabel(widget_2);
        label_4->setObjectName("label_4");

        gridLayout_2->addWidget(label_4, 4, 0, 1, 1);

        leNom = new QLineEdit(widget_2);
        leNom->setObjectName("leNom");
        leNom->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leNom, 3, 0, 1, 1);

        leRole = new QLineEdit(widget_2);
        leRole->setObjectName("leRole");
        leRole->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leRole, 1, 1, 1, 1);

        label_3 = new QLabel(widget_2);
        label_3->setObjectName("label_3");

        gridLayout_2->addWidget(label_3, 2, 0, 1, 1);

        label = new QLabel(widget_2);
        label->setObjectName("label");

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        label_2 = new QLabel(widget_2);
        label_2->setObjectName("label_2");

        gridLayout_2->addWidget(label_2, 0, 1, 1, 1);

        confirmButton_3 = new QPushButton(widget_2);
        confirmButton_3->setObjectName("confirmButton_3");
        confirmButton_3->setMinimumSize(QSize(0, 39));
        confirmButton_3->setMaximumSize(QSize(150, 16777215));
        confirmButton_3->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        confirmButton_3->setStyleSheet(QString::fromUtf8("QPushButton#confirmButton_3 {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    font: bold 14px \"Segoe UI\";\n"
"    border: 2px solid #E69A2D;\n"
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

        gridLayout_2->addWidget(confirmButton_3, 7, 1, 1, 1);

        lePrenom = new QLineEdit(widget_2);
        lePrenom->setObjectName("lePrenom");
        lePrenom->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(lePrenom, 5, 0, 1, 1);

        leCin = new QLineEdit(widget_2);
        leCin->setObjectName("leCin");
        leCin->setMinimumSize(QSize(0, 31));

        gridLayout_2->addWidget(leCin, 1, 0, 1, 1);


        gridLayout_3->addWidget(widget_2, 2, 0, 1, 1);

        widget_3 = new QWidget(employeeFormWidget);
        widget_3->setObjectName("widget_3");
        verticalLayout = new QVBoxLayout(widget_3);
        verticalLayout->setObjectName("verticalLayout");
        img = new QLabel(widget_3);
        img->setObjectName("img");
        img->setMinimumSize(QSize(146, 186));
        img->setMaximumSize(QSize(152, 150));

        verticalLayout->addWidget(img);

        widget_4 = new QWidget(widget_3);
        widget_4->setObjectName("widget_4");
        widget_4->setMinimumSize(QSize(0, 70));
        widget_4->setMaximumSize(QSize(16777215, 50));
        horizontalLayout_2 = new QHBoxLayout(widget_4);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        pushButton = new QPushButton(widget_4);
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

        horizontalLayout_2->addWidget(pushButton);


        verticalLayout->addWidget(widget_4);


        gridLayout_3->addWidget(widget_3, 2, 1, 1, 1);


        gridLayout->addWidget(employeeFormWidget, 2, 0, 1, 1);

        widget_5 = new QWidget(employeesPage);
        widget_5->setObjectName("widget_5");
        widget_5->setMinimumSize(QSize(0, 60));
        widget_5->setMaximumSize(QSize(580, 47));
        horizontalLayout_employeeTop = new QHBoxLayout(widget_5);
        horizontalLayout_employeeTop->setObjectName("horizontalLayout_employeeTop");
        leSearch = new QLineEdit(widget_5);
        leSearch->setObjectName("leSearch");
        leSearch->setMaximumSize(QSize(16777215, 30));

        horizontalLayout_employeeTop->addWidget(leSearch);

        pdfButton = new QPushButton(widget_5);
        pdfButton->setObjectName("pdfButton");
        pdfButton->setMinimumSize(QSize(50, 50));
        pdfButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        pdfButton->setStyleSheet(QString::fromUtf8("background-color:none;\n"
"border:none"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/icons/Assets/pdf.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pdfButton->setIcon(icon8);
        pdfButton->setIconSize(QSize(40, 40));

        horizontalLayout_employeeTop->addWidget(pdfButton);

        sortButton = new QPushButton(widget_5);
        sortButton->setObjectName("sortButton");
        sortButton->setMinimumSize(QSize(50, 50));
        sortButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        sortButton->setStyleSheet(QString::fromUtf8("background-color:none;\n"
"border:none"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/icons/Assets/sort.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        sortButton->setIcon(icon9);
        sortButton->setIconSize(QSize(40, 40));

        horizontalLayout_employeeTop->addWidget(sortButton);


        gridLayout->addWidget(widget_5, 0, 0, 1, 1);

        employeeList = new QTableView(employeesPage);
        employeeList->setObjectName("employeeList");
        employeeList->setMinimumSize(QSize(750, 364));
        employeeList->setMaximumSize(QSize(1000, 350));
        employeeList->viewport()->setProperty("cursor", QVariant(QCursor(Qt::CursorShape::PointingHandCursor)));

        gridLayout->addWidget(employeeList, 1, 0, 1, 1);

        stackedWidget->addWidget(employeesPage);
        stats = new QWidget();
        stats->setObjectName("stats");
        stackedWidget->addWidget(stats);

        verticalLayout_main->addWidget(stackedWidget);


        horizontalLayout->addLayout(verticalLayout_main);

        Gemployee->setCentralWidget(centralwidget);

        retranslateUi(Gemployee);

        stackedWidget->setCurrentIndex(0);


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
        label_5->setText(QCoreApplication::translate("Gemployee", "Email", nullptr));
        label_7->setText(QCoreApplication::translate("Gemployee", "Salaire", nullptr));
        label_6->setText(QCoreApplication::translate("Gemployee", "Tel", nullptr));
        label_4->setText(QCoreApplication::translate("Gemployee", "Prenom", nullptr));
        label_3->setText(QCoreApplication::translate("Gemployee", "Nom", nullptr));
        label->setText(QCoreApplication::translate("Gemployee", "Cin", nullptr));
        label_2->setText(QCoreApplication::translate("Gemployee", "Role", nullptr));
        confirmButton_3->setText(QCoreApplication::translate("Gemployee", "Confirm", nullptr));
        img->setText(QString());
        pushButton->setText(QString());
        leSearch->setPlaceholderText(QCoreApplication::translate("Gemployee", "Search Employees...", nullptr));
        pdfButton->setText(QString());
        sortButton->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class Gemployee: public Ui_Gemployee {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GEMPLOYEE_H
