/********************************************************************************
** Form generated from reading UI file 'projet.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PROJET_H
#define UI_PROJET_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_projet
{
public:
    QWidget *centralwidget;
    QWidget *widget_2;
    QWidget *widget;
    QWidget *widget_10;
    QVBoxLayout *verticalLayout_3;
    QPushButton *helpBtn;
    QWidget *widget_9;
    QVBoxLayout *verticalLayout_4;
    QPushButton *homeBtn;
    QPushButton *dataBtn;
    QPushButton *reportsBtn;
    QPushButton *graphsBtn;
    QPushButton *graphsBtn_3;
    QPushButton *graphsBtn_2;
    QSpacerItem *verticalSpacer;
    QWidget *widget_8;
    QVBoxLayout *verticalLayout_2;
    QPushButton *menuBtn;
    QLabel *label_3;
    QWidget *header;
    QFrame *frame;
    QPushButton *pushButton_3;
    QPushButton *mail;
    QPushButton *stat;
    QFrame *frame_3;
    QPushButton *pushButton_8;
    QPushButton *pushButton_7;
    QPushButton *pushButton_6;
    QFrame *frame_2;
    QPushButton *pushButton;
    QLineEdit *lineEdit;
    QWidget *nav;
    QWidget *rightmenu;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QTableView *tableView;
    QWidget *page_2;
    QTableWidget *tableWidget_2;
    QFrame *frame_4;
    QPushButton *pushButton_2;
    QLineEdit *lineEdit_2;
    QWidget *widget_5;
    QLabel *label_21;
    QWidget *leftmenu;
    QWidget *widget_4;
    QDateEdit *date_fin;
    QLabel *label_20;
    QLabel *label_5;
    QDateEdit *date_deb;
    QPushButton *add;
    QLineEdit *nom;
    QLabel *label_18;
    QLineEdit *budget;
    QLabel *label_17;
    QLabel *label_19;
    QLabel *label_15;
    QLineEdit *id;
    QLabel *label_22;
    QLineEdit *statue;
    QPushButton *up;
    QWidget *affichage;
    QTableWidget *tp;
    QPushButton *ref;

    void setupUi(QMainWindow *projet)
    {
        if (projet->objectName().isEmpty())
            projet->setObjectName("projet");
        projet->resize(1156, 584);
        centralwidget = new QWidget(projet);
        centralwidget->setObjectName("centralwidget");
        widget_2 = new QWidget(centralwidget);
        widget_2->setObjectName("widget_2");
        widget_2->setGeometry(QRect(0, 0, 1152, 599));
        widget_2->setMaximumSize(QSize(1500, 1500));
        widget = new QWidget(widget_2);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(0, 0, 150, 601));
        widget->setMinimumSize(QSize(150, 0));
        widget->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 0, 0);\n"
"background-color: rgb(113, 113, 113);\n"
""));
        widget_10 = new QWidget(widget);
        widget_10->setObjectName("widget_10");
        widget_10->setGeometry(QRect(0, 494, 150, 105));
        widget_10->setMinimumSize(QSize(113, 105));
        verticalLayout_3 = new QVBoxLayout(widget_10);
        verticalLayout_3->setSpacing(5);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(5, 5, 0, 5);
        helpBtn = new QPushButton(widget_10);
        helpBtn->setObjectName("helpBtn");
        helpBtn->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"font-family:sans-serif;\n"
"font-size:12px;\n"
"color:#FFFFE7;\n"
"background-color:transparent;\n"
"border:none;\n"
"min-height: 11px;\n"
"text-align:left;\n"
"padding-left:10px;\n"
"}\n"
"QPushButton:hover{\n"
"background-color:#929292;\n"
"min-height:80px\n"
"}\n"
"\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon /logoutlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        helpBtn->setIcon(icon);

        verticalLayout_3->addWidget(helpBtn);

        widget_9 = new QWidget(widget);
        widget_9->setObjectName("widget_9");
        widget_9->setGeometry(QRect(0, 90, 150, 404));
        widget_9->setMinimumSize(QSize(150, 250));
        verticalLayout_4 = new QVBoxLayout(widget_9);
        verticalLayout_4->setSpacing(5);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(5, 5, 0, 5);
        homeBtn = new QPushButton(widget_9);
        homeBtn->setObjectName("homeBtn");
        homeBtn->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"font-family:sans-serif;\n"
"font-size:16px;\n"
"color:#FFFFE7;\n"
"background-color:#929292;\n"
"border:none;\n"
"min-height:20px;\n"
"text-align:left;\n"
"padding-left:10px;\n"
"}\n"
"QPushButton:hover{\n"
"background-color:#929292;\n"
"min-height:80px\n"
"}\n"
"\n"
""));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icon /projectlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        homeBtn->setIcon(icon1);

        verticalLayout_4->addWidget(homeBtn);

        dataBtn = new QPushButton(widget_9);
        dataBtn->setObjectName("dataBtn");
        dataBtn->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"font-family:sans-serif;\n"
"font-size:12px;\n"
"color:#FFFFE7;\n"
"background-color:transparent;\n"
"border:none;\n"
"min-height: 11px;\n"
"text-align:left;\n"
"padding-left:10px;\n"
"}\n"
"QPushButton:hover{\n"
"background-color:#929292;\n"
"min-height:80px\n"
"}\n"
"\n"
""));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/icon /planlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        dataBtn->setIcon(icon2);

        verticalLayout_4->addWidget(dataBtn);

        reportsBtn = new QPushButton(widget_9);
        reportsBtn->setObjectName("reportsBtn");
        reportsBtn->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"font-family:sans-serif;\n"
"font-size:12px;\n"
"color:#FFFFE7;\n"
"background-color:transparent;\n"
"border:none;\n"
"min-height: 11px;\n"
"text-align:left;\n"
"padding-left:10px;\n"
"}\n"
"QPushButton:hover{\n"
"background-color:#929292;\n"
"min-height:80px\n"
"}\n"
"\n"
""));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/icon /employeeslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        reportsBtn->setIcon(icon3);

        verticalLayout_4->addWidget(reportsBtn);

        graphsBtn = new QPushButton(widget_9);
        graphsBtn->setObjectName("graphsBtn");
        graphsBtn->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"font-family:sans-serif;\n"
"font-size:12px;\n"
"color:#FFFFE7;\n"
"background-color:transparent;\n"
"border:none;\n"
"min-height: 11px;\n"
"text-align:left;\n"
"padding-left:10px;\n"
"}\n"
"QPushButton:hover{\n"
"background-color:#929292;\n"
"min-height:80px\n"
"}\n"
"\n"
""));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/icon /clientslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        graphsBtn->setIcon(icon4);

        verticalLayout_4->addWidget(graphsBtn);

        graphsBtn_3 = new QPushButton(widget_9);
        graphsBtn_3->setObjectName("graphsBtn_3");
        graphsBtn_3->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"font-family:sans-serif;\n"
"font-size:12px;\n"
"color:#FFFFE7;\n"
"background-color:transparent;\n"
"border:none;\n"
"min-height: 11px;\n"
"text-align:left;\n"
"padding-left:10px;\n"
"}\n"
"QPushButton:hover{\n"
"background-color:#929292;\n"
"min-height:80px\n"
"}\n"
"\n"
""));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/icon /ressourceslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        graphsBtn_3->setIcon(icon5);

        verticalLayout_4->addWidget(graphsBtn_3);

        graphsBtn_2 = new QPushButton(widget_9);
        graphsBtn_2->setObjectName("graphsBtn_2");
        graphsBtn_2->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"font-family:sans-serif;\n"
"font-size:12px;\n"
"color:#FFFFE7;\n"
"background-color:transparent;\n"
"border:none;\n"
"min-height: 11px;\n"
"text-align:left;\n"
"padding-left:10px;\n"
"}\n"
"QPushButton:hover{\n"
"background-color:#929292;\n"
"min-height:80px\n"
"}\n"
"\n"
""));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/icon /providerlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        graphsBtn_2->setIcon(icon6);

        verticalLayout_4->addWidget(graphsBtn_2);

        verticalSpacer = new QSpacerItem(10, 30, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_4->addItem(verticalSpacer);

        widget_8 = new QWidget(widget);
        widget_8->setObjectName("widget_8");
        widget_8->setGeometry(QRect(0, 0, 150, 90));
        widget_8->setMinimumSize(QSize(50, 20));
        verticalLayout_2 = new QVBoxLayout(widget_8);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(5, 5, 0, 5);
        menuBtn = new QPushButton(widget_8);
        menuBtn->setObjectName("menuBtn");
        menuBtn->setMinimumSize(QSize(0, 50));
        menuBtn->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color:transparent;\n"
"border:null;\n"
"min-width:50px;\n"
"min-height:50px;\n"
"padding-left:-80px}"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/icon /logo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        menuBtn->setIcon(icon7);
        menuBtn->setIconSize(QSize(80, 80));
        label_3 = new QLabel(menuBtn);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(60, 20, 81, 23));
        label_3->setStyleSheet(QString::fromUtf8("font: 9pt \"Segoe Script\";\n"
"color:rgb(255, 170, 0);"));

        verticalLayout_2->addWidget(menuBtn);

        header = new QWidget(widget_2);
        header->setObjectName("header");
        header->setGeometry(QRect(170, 10, 981, 51));
        header->setStyleSheet(QString::fromUtf8("/* Base QWidget Style */\n"
"QWidget {\n"
"    background-color: #2C2F33;  /* Dark gray background */\n"
"    color: #FFFFFF;  /* White text for contrast */\n"
"    border: 2px solid #23272A;  /* Darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"}\n"
"\n"
"/* QWidget with focus */\n"
"QWidget:focus {\n"
"    border: 2px solid #FFB43E;  /* Highlighted border on focus */\n"
"    background-color: #3B3E42;  /* Slightly lighter background */\n"
"}\n"
"\n"
"/* Disabled QWidget */\n"
"QWidget:disabled {\n"
"    background-color: #4F545C;  /* Muted dark gray */\n"
"    color: #B0B3B8;  /* Soft gray text */\n"
"    border: 2px solid #3B3E42;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QWidget:hover {\n"
"    background-color: #40444B;  /* Slightly lighter background */\n"
"}\n"
""));
        frame = new QFrame(header);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(140, 0, 191, 41));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        pushButton_3 = new QPushButton(frame);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setGeometry(QRect(20, 10, 41, 29));
        pushButton_3->setStyleSheet(QString::fromUtf8("background-color:transparent;\n"
"border:null;\n"
"/* Base QPushButton style */\n"
"QPushButton {\n"
"    background-color: #FFB43E;  /* Warm orange background */\n"
"    color: #FFFFFF;  /* White text */\n"
"    border: 2px solid #D98A23;  /* Slightly darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"    padding: 8px 16px;  /* Padding for a good button size */\n"
"    font-size: 14px;  /* Font size */\n"
"    font-weight: bold;  /* Bold text */\n"
"    transition: all 0.3s ease-in-out;  /* Smooth transition for hover and click */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QPushButton:hover {\n"
"    background-color: #FFA726;  /* Lighter orange */\n"
"    border: 2px solid #E07A2C;  /* Slightly darker border */\n"
"    transform: scale(1.05);  /* Slight zoom effect */\n"
"}\n"
"\n"
"/* Pressed effect */\n"
"QPushButton:pressed {\n"
"    background-color: #FF9800;  /* Darker orange */\n"
"    border: 2px solid #C76A1B;  /* Even darker border */\n"
"    transform: scale(0.95);  /* Slight shrink"
                        " effect */\n"
"}\n"
"\n"
"/* Disabled state */\n"
"QPushButton:disabled {\n"
"    background-color: #D9A76B;  /* Muted orange */\n"
"    color: #B0BEC5;  /* Muted text color */\n"
"    border: 2px solid #B8865B;  /* Softer border */\n"
"    transform: none;  /* No animation when disabled */\n"
"}\n"
""));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/icon /micro.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_3->setIcon(icon8);
        pushButton_3->setIconSize(QSize(30, 30));
        mail = new QPushButton(frame);
        mail->setObjectName("mail");
        mail->setGeometry(QRect(80, 10, 41, 29));
        mail->setStyleSheet(QString::fromUtf8("background-color:transparent;\n"
"border:null;\n"
"/* Base QPushButton style */\n"
"QPushButton {\n"
"    background-color: #FFB43E;  /* Warm orange background */\n"
"    color: #FFFFFF;  /* White text */\n"
"    border: 2px solid #D98A23;  /* Slightly darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"    padding: 8px 16px;  /* Padding for a good button size */\n"
"    font-size: 14px;  /* Font size */\n"
"    font-weight: bold;  /* Bold text */\n"
"    transition: all 0.3s ease-in-out;  /* Smooth transition for hover and click */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QPushButton:hover {\n"
"    background-color: #FFA726;  /* Lighter orange */\n"
"    border: 2px solid #E07A2C;  /* Slightly darker border */\n"
"    transform: scale(1.05);  /* Slight zoom effect */\n"
"}\n"
"\n"
"/* Pressed effect */\n"
"QPushButton:pressed {\n"
"    background-color: #FF9800;  /* Darker orange */\n"
"    border: 2px solid #C76A1B;  /* Even darker border */\n"
"    transform: scale(0.95);  /* Slight shrink"
                        " effect */\n"
"}\n"
"\n"
"/* Disabled state */\n"
"QPushButton:disabled {\n"
"    background-color: #D9A76B;  /* Muted orange */\n"
"    color: #B0BEC5;  /* Muted text color */\n"
"    border: 2px solid #B8865B;  /* Softer border */\n"
"    transform: none;  /* No animation when disabled */\n"
"}\n"
""));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/icon /afficher.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        mail->setIcon(icon9);
        mail->setIconSize(QSize(30, 30));
        stat = new QPushButton(frame);
        stat->setObjectName("stat");
        stat->setGeometry(QRect(140, 10, 41, 29));
        stat->setStyleSheet(QString::fromUtf8("background-color:transparent;\n"
"border:null;"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/icon /stat.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        stat->setIcon(icon10);
        stat->setIconSize(QSize(30, 30));
        frame_3 = new QFrame(header);
        frame_3->setObjectName("frame_3");
        frame_3->setGeometry(QRect(800, 0, 151, 41));
        frame_3->setFrameShape(QFrame::Shape::StyledPanel);
        frame_3->setFrameShadow(QFrame::Shadow::Raised);
        pushButton_8 = new QPushButton(frame_3);
        pushButton_8->setObjectName("pushButton_8");
        pushButton_8->setGeometry(QRect(50, 10, 41, 29));
        pushButton_7 = new QPushButton(frame_3);
        pushButton_7->setObjectName("pushButton_7");
        pushButton_7->setGeometry(QRect(100, 10, 41, 29));
        pushButton_6 = new QPushButton(frame_3);
        pushButton_6->setObjectName("pushButton_6");
        pushButton_6->setGeometry(QRect(0, 10, 41, 29));
        frame_2 = new QFrame(header);
        frame_2->setObjectName("frame_2");
        frame_2->setGeometry(QRect(440, 10, 221, 31));
        frame_2->setFrameShape(QFrame::Shape::StyledPanel);
        frame_2->setFrameShadow(QFrame::Shadow::Raised);
        pushButton = new QPushButton(frame_2);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(140, 0, 91, 29));
        pushButton->setStyleSheet(QString::fromUtf8("background-color:transparent;\n"
"border:null;"));
        QIcon icon11;
        icon11.addFile(QString::fromUtf8(":/icon /searchressources.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton->setIcon(icon11);
        pushButton->setIconSize(QSize(30, 30));
        lineEdit = new QLineEdit(frame_2);
        lineEdit->setObjectName("lineEdit");
        lineEdit->setGeometry(QRect(10, 0, 113, 31));
        lineEdit->setStyleSheet(QString::fromUtf8("/* Base QLineEdit style */\n"
"QLineEdit {\n"
"    background-color: #E3F2FD;  /* Light blue background */\n"
"    color: #1A237E;  /* Dark blue text for readability */\n"
"    border: 2px solid #1976D2;  /* Primary blue border */\n"
"    border-radius: 6px;  /* Rounded corners */\n"
"    padding: 6px;  /* Inner padding for spacing */\n"
"    font-size: 14px;  /* Font size */\n"
"    selection-background-color: #1565C0;  /* Darker blue when selecting text */\n"
"    selection-color: #FFFFFF;  /* White text when selected */\n"
"}\n"
"\n"
"/* When QLineEdit is focused */\n"
"QLineEdit:focus {\n"
"    border: 2px solid #0D47A1;  /* Darker blue border when focused */\n"
"    background-color: #BBDEFB;  /* Slightly lighter blue background */\n"
"}\n"
"\n"
"/* When QLineEdit is disabled */\n"
"QLineEdit:disabled {\n"
"    background-color: #B0BEC5;  /* Grayish-blue background */\n"
"    color: #546E7A;  /* Muted grayish text */\n"
"    border: 2px solid #90A4AE;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Placeholder "
                        "text style */\n"
"QLineEdit::placeholder {\n"
"    color: #5C6BC0;  /* Soft purple-blue placeholder */\n"
"    font-style: italic;  /* Italic placeholder for distinction */\n"
"}\n"
""));
        nav = new QWidget(widget_2);
        nav->setObjectName("nav");
        nav->setGeometry(QRect(170, 60, 981, 521));
        rightmenu = new QWidget(nav);
        rightmenu->setObjectName("rightmenu");
        rightmenu->setGeometry(QRect(480, 0, 511, 511));
        rightmenu->setStyleSheet(QString::fromUtf8(""));
        stackedWidget = new QStackedWidget(rightmenu);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(10, 0, 481, 501));
        page = new QWidget();
        page->setObjectName("page");
        page->setStyleSheet(QString::fromUtf8("/* Base QWidget Style */\n"
"QWidget {\n"
"    background-color: #2C2F33;  /* Dark gray background */\n"
"    color: #FFFFFF;  /* White text for contrast */\n"
"    border: 2px solid #23272A;  /* Darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"}\n"
"\n"
"/* QWidget with focus */\n"
"QWidget:focus {\n"
"    border: 2px solid #FFB43E;  /* Highlighted border on focus */\n"
"    background-color: #3B3E42;  /* Slightly lighter background */\n"
"}\n"
"\n"
"/* Disabled QWidget */\n"
"QWidget:disabled {\n"
"    background-color: #4F545C;  /* Muted dark gray */\n"
"    color: #B0B3B8;  /* Soft gray text */\n"
"    border: 2px solid #3B3E42;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QWidget:hover {\n"
"    background-color: #40444B;  /* Slightly lighter background */\n"
"}\n"
""));
        tableView = new QTableView(page);
        tableView->setObjectName("tableView");
        tableView->setGeometry(QRect(0, 50, 471, 451));
        tableView->setStyleSheet(QString::fromUtf8("/* QHeaderView style */\n"
"QHeaderView::section {\n"
"    background-color: #2c3e50; /* Background color */\n"
"    color: #ecf0f1; /* Text color */\n"
"    font-weight: bold; /* Bold font */\n"
"    font-size: 12px; /* Font size */\n"
"    border: 1px solid #34495e; /* Border */\n"
"    padding: 8px; /* Padding */\n"
"    text-align: center; /* Text alignment */\n"
"}\n"
"\n"
"/* QTableWidget and QTableView style */\n"
"QTableWidget, QTableView {\n"
"    alternate-background-color: #ecf0f1; /* Alternate row background color */\n"
"    background-color: #ecf0f1; /* Background color */\n"
"    selection-background-color: #3498db; /* Selection background color */\n"
"    selection-color: #ffffff; /* Selection text color */\n"
"    border: 1px solid #bdc3c7; /* Border */\n"
"}\n"
"\n"
"/* QTableWidget item style */\n"
"QTableWidget::item {\n"
"    padding: 5px; /* Padding */\n"
"    border-bottom: 1px solid #bdc3c7; /* Bottom border */\n"
"}\n"
"\n"
"/* QTableWidget item when selected */\n"
"QTableWidget::item:s"
                        "elected {\n"
"    background-color: #3498db; /* Selection background color */\n"
"    color: #ffffff; /* Selection text color */\n"
"}\n"
""));
        stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        page_2->setStyleSheet(QString::fromUtf8("/* Base QWidget Style */\n"
"QWidget {\n"
"    background-color: #2C2F33;  /* Dark gray background */\n"
"    color: #FFFFFF;  /* White text for contrast */\n"
"    border: 2px solid #23272A;  /* Darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"}\n"
"\n"
"/* QWidget with focus */\n"
"QWidget:focus {\n"
"    border: 2px solid #FFB43E;  /* Highlighted border on focus */\n"
"    background-color: #3B3E42;  /* Slightly lighter background */\n"
"}\n"
"\n"
"/* Disabled QWidget */\n"
"QWidget:disabled {\n"
"    background-color: #4F545C;  /* Muted dark gray */\n"
"    color: #B0B3B8;  /* Soft gray text */\n"
"    border: 2px solid #3B3E42;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QWidget:hover {\n"
"    background-color: #40444B;  /* Slightly lighter background */\n"
"}\n"
""));
        tableWidget_2 = new QTableWidget(page_2);
        if (tableWidget_2->columnCount() < 5)
            tableWidget_2->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        tableWidget_2->setObjectName("tableWidget_2");
        tableWidget_2->setGeometry(QRect(0, 90, 611, 251));
        tableWidget_2->setStyleSheet(QString::fromUtf8("/* QHeaderView style */\n"
"QHeaderView::section {\n"
"    background-color: #FFB43E;  /* Header background */\n"
"    color: #FFFFFF;             /* Header text color */\n"
"    font-weight: bold;          /* Bold font */\n"
"    font-size: 14px;            /* Font size */\n"
"    border: 1px solid #D98A23;  /* Slightly softer border */\n"
"    padding: 6px;               /* Padding for better spacing */\n"
"    text-align: center;         /* Centered text */\n"
"}\n"
"\n"
"/* QTableWidget and QTableView base style */\n"
"QTableWidget, QTableView {\n"
"    background-color: #FFF7E6;  /* Light warm background */\n"
"    alternate-background-color: #FFE0B2; /* Alternate row color */\n"
"    selection-background-color: #FF9500; /* Selection highlight */\n"
"    selection-color: #FFFFFF;   /* Selected text color */\n"
"    border: 1px solid #D98A23;  /* Outer border */\n"
"}\n"
"\n"
"/* Table items */\n"
"QTableWidget::item, QTableView::item {\n"
"    padding: 6px;               /* Spacing inside cells */\n"
"   "
                        " border-bottom: 1px solid #FFD27F; /* Soft bottom border */\n"
"}\n"
"\n"
"/* Highlight selected items */\n"
"QTableWidget::item:selected, QTableView::item:selected {\n"
"    background-color: #FF9500;  /* Selection color */\n"
"    color: #FFFFFF;             /* Text color */\n"
"    border: 1px solid #D98A23;  /* Border around selected item */\n"
"}\n"
""));
        frame_4 = new QFrame(page_2);
        frame_4->setObjectName("frame_4");
        frame_4->setGeometry(QRect(120, 50, 241, 31));
        frame_4->setFrameShape(QFrame::Shape::StyledPanel);
        frame_4->setFrameShadow(QFrame::Shadow::Raised);
        pushButton_2 = new QPushButton(frame_4);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(140, 0, 91, 29));
        pushButton_2->setStyleSheet(QString::fromUtf8("background-color:transparent;\n"
"border:null;"));
        QIcon icon12;
        icon12.addFile(QString::fromUtf8(":/icon /envoye.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_2->setIcon(icon12);
        pushButton_2->setIconSize(QSize(50, 50));
        lineEdit_2 = new QLineEdit(frame_4);
        lineEdit_2->setObjectName("lineEdit_2");
        lineEdit_2->setGeometry(QRect(10, 0, 113, 31));
        lineEdit_2->setStyleSheet(QString::fromUtf8("/* Base QLineEdit style */\n"
"QLineEdit {\n"
"    background-color: #E3F2FD;  /* Light blue background */\n"
"    color: #1A237E;  /* Dark blue text for readability */\n"
"    border: 2px solid #1976D2;  /* Primary blue border */\n"
"    border-radius: 6px;  /* Rounded corners */\n"
"    padding: 6px;  /* Inner padding for spacing */\n"
"    font-size: 14px;  /* Font size */\n"
"    selection-background-color: #1565C0;  /* Darker blue when selecting text */\n"
"    selection-color: #FFFFFF;  /* White text when selected */\n"
"}\n"
"\n"
"/* When QLineEdit is focused */\n"
"QLineEdit:focus {\n"
"    border: 2px solid #0D47A1;  /* Darker blue border when focused */\n"
"    background-color: #BBDEFB;  /* Slightly lighter blue background */\n"
"}\n"
"\n"
"/* When QLineEdit is disabled */\n"
"QLineEdit:disabled {\n"
"    background-color: #B0BEC5;  /* Grayish-blue background */\n"
"    color: #546E7A;  /* Muted grayish text */\n"
"    border: 2px solid #90A4AE;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Placeholder "
                        "text style */\n"
"QLineEdit::placeholder {\n"
"    color: #5C6BC0;  /* Soft purple-blue placeholder */\n"
"    font-style: italic;  /* Italic placeholder for distinction */\n"
"}\n"
""));
        widget_5 = new QWidget(page_2);
        widget_5->setObjectName("widget_5");
        widget_5->setGeometry(QRect(110, 10, 281, 41));
        label_21 = new QLabel(widget_5);
        label_21->setObjectName("label_21");
        label_21->setGeometry(QRect(80, 10, 141, 31));
        label_21->setStyleSheet(QString::fromUtf8("font: 9pt \"Rockwell\";\n"
"color:rgb(255, 170, 0);"));
        stackedWidget->addWidget(page_2);
        leftmenu = new QWidget(nav);
        leftmenu->setObjectName("leftmenu");
        leftmenu->setGeometry(QRect(0, 0, 331, 511));
        widget_4 = new QWidget(leftmenu);
        widget_4->setObjectName("widget_4");
        widget_4->setGeometry(QRect(0, 10, 261, 401));
        widget_4->setStyleSheet(QString::fromUtf8("/* Base QWidget Style */\n"
"QWidget {\n"
"    background-color: #2C2F33;  /* Dark gray background */\n"
"    color: #FFFFFF;  /* White text for contrast */\n"
"    border: 2px solid #23272A;  /* Darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"}\n"
"\n"
"/* QWidget with focus */\n"
"QWidget:focus {\n"
"    border: 2px solid #FFB43E;  /* Highlighted border on focus */\n"
"    background-color: #3B3E42;  /* Slightly lighter background */\n"
"}\n"
"\n"
"/* Disabled QWidget */\n"
"QWidget:disabled {\n"
"    background-color: #4F545C;  /* Muted dark gray */\n"
"    color: #B0B3B8;  /* Soft gray text */\n"
"    border: 2px solid #3B3E42;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QWidget:hover {\n"
"    background-color: #40444B;  /* Slightly lighter background */\n"
"}\n"
""));
        date_fin = new QDateEdit(widget_4);
        date_fin->setObjectName("date_fin");
        date_fin->setGeometry(QRect(90, 260, 110, 26));
        label_20 = new QLabel(widget_4);
        label_20->setObjectName("label_20");
        label_20->setGeometry(QRect(0, 190, 51, 20));
        label_5 = new QLabel(widget_4);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(0, 230, 81, 20));
        date_deb = new QDateEdit(widget_4);
        date_deb->setObjectName("date_deb");
        date_deb->setGeometry(QRect(90, 230, 110, 26));
        add = new QPushButton(widget_4);
        add->setObjectName("add");
        add->setGeometry(QRect(10, 320, 101, 31));
        add->setMaximumSize(QSize(141, 16777215));
        add->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        add->setStyleSheet(QString::fromUtf8("/* Base QPushButton style */\n"
"QPushButton {\n"
"    background-color: #FFB43E;  /* Warm orange background */\n"
"    color: #FFFFFF;  /* White text */\n"
"    border: 2px solid #D98A23;  /* Slightly darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"    padding: 8px 16px;  /* Padding for a good button size */\n"
"    font-size: 14px;  /* Font size */\n"
"    font-weight: bold;  /* Bold text */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QPushButton:hover {\n"
"    background-color: #FFA726;  /* Lighter orange */\n"
"    border: 2px solid #E07A2C;  /* Slightly darker border */\n"
"}\n"
"\n"
"/* Pressed effect */\n"
"QPushButton:pressed {\n"
"    background-color: #FF9800;  /* Darker orange */\n"
"    border: 2px solid #C76A1B;  /* Even darker border */\n"
"}\n"
"\n"
"/* Disabled state */\n"
"QPushButton:disabled {\n"
"    background-color: #D9A76B;  /* Muted orange */\n"
"    color: #B0BEC5;  /* Muted text color */\n"
"    border: 2px solid #B8865B;  /* Softer border */\n"
"}\n"
""));
        nom = new QLineEdit(widget_4);
        nom->setObjectName("nom");
        nom->setGeometry(QRect(80, 110, 151, 26));
        nom->setStyleSheet(QString::fromUtf8("/* Base QLineEdit style */\n"
"QLineEdit {\n"
"    background-color: #E3F2FD;  /* Light blue background */\n"
"    color: #1A237E;  /* Dark blue text for readability */\n"
"    border: 2px solid #1976D2;  /* Primary blue border */\n"
"    border-radius: 6px;  /* Rounded corners */\n"
"    padding: 6px;  /* Inner padding for spacing */\n"
"    font-size: 14px;  /* Font size */\n"
"    selection-background-color: #1565C0;  /* Darker blue when selecting text */\n"
"    selection-color: #FFFFFF;  /* White text when selected */\n"
"}\n"
"\n"
"/* When QLineEdit is focused */\n"
"QLineEdit:focus {\n"
"    border: 2px solid #0D47A1;  /* Darker blue border when focused */\n"
"    background-color: #BBDEFB;  /* Slightly lighter blue background */\n"
"}\n"
"\n"
"/* When QLineEdit is disabled */\n"
"QLineEdit:disabled {\n"
"    background-color: #B0BEC5;  /* Grayish-blue background */\n"
"    color: #546E7A;  /* Muted grayish text */\n"
"    border: 2px solid #90A4AE;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Placeholder "
                        "text style */\n"
"QLineEdit::placeholder {\n"
"    color: #5C6BC0;  /* Soft purple-blue placeholder */\n"
"    font-style: italic;  /* Italic placeholder for distinction */\n"
"}\n"
""));
        label_18 = new QLabel(widget_4);
        label_18->setObjectName("label_18");
        label_18->setGeometry(QRect(0, 110, 41, 20));
        budget = new QLineEdit(widget_4);
        budget->setObjectName("budget");
        budget->setGeometry(QRect(80, 150, 151, 26));
        budget->setStyleSheet(QString::fromUtf8("/* Base QLineEdit style */\n"
"QLineEdit {\n"
"    background-color: #E3F2FD;  /* Light blue background */\n"
"    color: #1A237E;  /* Dark blue text for readability */\n"
"    border: 2px solid #1976D2;  /* Primary blue border */\n"
"    border-radius: 6px;  /* Rounded corners */\n"
"    padding: 6px;  /* Inner padding for spacing */\n"
"    font-size: 14px;  /* Font size */\n"
"    selection-background-color: #1565C0;  /* Darker blue when selecting text */\n"
"    selection-color: #FFFFFF;  /* White text when selected */\n"
"}\n"
"\n"
"/* When QLineEdit is focused */\n"
"QLineEdit:focus {\n"
"    border: 2px solid #0D47A1;  /* Darker blue border when focused */\n"
"    background-color: #BBDEFB;  /* Slightly lighter blue background */\n"
"}\n"
"\n"
"/* When QLineEdit is disabled */\n"
"QLineEdit:disabled {\n"
"    background-color: #B0BEC5;  /* Grayish-blue background */\n"
"    color: #546E7A;  /* Muted grayish text */\n"
"    border: 2px solid #90A4AE;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Placeholder "
                        "text style */\n"
"QLineEdit::placeholder {\n"
"    color: #5C6BC0;  /* Soft purple-blue placeholder */\n"
"    font-style: italic;  /* Italic placeholder for distinction */\n"
"}\n"
""));
        label_17 = new QLabel(widget_4);
        label_17->setObjectName("label_17");
        label_17->setGeometry(QRect(0, 260, 81, 21));
        label_19 = new QLabel(widget_4);
        label_19->setObjectName("label_19");
        label_19->setGeometry(QRect(0, 150, 51, 20));
        label_15 = new QLabel(widget_4);
        label_15->setObjectName("label_15");
        label_15->setGeometry(QRect(40, 10, 161, 31));
        label_15->setStyleSheet(QString::fromUtf8("font: 9pt \"Rockwell\";\n"
"color:rgb(255, 170, 0);"));
        id = new QLineEdit(widget_4);
        id->setObjectName("id");
        id->setGeometry(QRect(80, 70, 151, 26));
        id->setStyleSheet(QString::fromUtf8("/* Base QLineEdit style */\n"
"QLineEdit {\n"
"    background-color: #E3F2FD;  /* Light blue background */\n"
"    color: #1A237E;  /* Dark blue text for readability */\n"
"    border: 2px solid #1976D2;  /* Primary blue border */\n"
"    border-radius: 6px;  /* Rounded corners */\n"
"    padding: 6px;  /* Inner padding for spacing */\n"
"    font-size: 14px;  /* Font size */\n"
"    selection-background-color: #1565C0;  /* Darker blue when selecting text */\n"
"    selection-color: #FFFFFF;  /* White text when selected */\n"
"}\n"
"\n"
"/* When QLineEdit is focused */\n"
"QLineEdit:focus {\n"
"    border: 2px solid #0D47A1;  /* Darker blue border when focused */\n"
"    background-color: #BBDEFB;  /* Slightly lighter blue background */\n"
"}\n"
"\n"
"/* When QLineEdit is disabled */\n"
"QLineEdit:disabled {\n"
"    background-color: #B0BEC5;  /* Grayish-blue background */\n"
"    color: #546E7A;  /* Muted grayish text */\n"
"    border: 2px solid #90A4AE;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Placeholder "
                        "text style */\n"
"QLineEdit::placeholder {\n"
"    color: #5C6BC0;  /* Soft purple-blue placeholder */\n"
"    font-style: italic;  /* Italic placeholder for distinction */\n"
"}\n"
""));
        label_22 = new QLabel(widget_4);
        label_22->setObjectName("label_22");
        label_22->setGeometry(QRect(0, 70, 41, 20));
        statue = new QLineEdit(widget_4);
        statue->setObjectName("statue");
        statue->setGeometry(QRect(80, 190, 151, 26));
        statue->setStyleSheet(QString::fromUtf8("/* Base QLineEdit style */\n"
"QLineEdit {\n"
"    background-color: #E3F2FD;  /* Light blue background */\n"
"    color: #1A237E;  /* Dark blue text for readability */\n"
"    border: 2px solid #1976D2;  /* Primary blue border */\n"
"    border-radius: 6px;  /* Rounded corners */\n"
"    padding: 6px;  /* Inner padding for spacing */\n"
"    font-size: 14px;  /* Font size */\n"
"    selection-background-color: #1565C0;  /* Darker blue when selecting text */\n"
"    selection-color: #FFFFFF;  /* White text when selected */\n"
"}\n"
"\n"
"/* When QLineEdit is focused */\n"
"QLineEdit:focus {\n"
"    border: 2px solid #0D47A1;  /* Darker blue border when focused */\n"
"    background-color: #BBDEFB;  /* Slightly lighter blue background */\n"
"}\n"
"\n"
"/* When QLineEdit is disabled */\n"
"QLineEdit:disabled {\n"
"    background-color: #B0BEC5;  /* Grayish-blue background */\n"
"    color: #546E7A;  /* Muted grayish text */\n"
"    border: 2px solid #90A4AE;  /* Soft gray border */\n"
"}\n"
"\n"
"/* Placeholder "
                        "text style */\n"
"QLineEdit::placeholder {\n"
"    color: #5C6BC0;  /* Soft purple-blue placeholder */\n"
"    font-style: italic;  /* Italic placeholder for distinction */\n"
"}\n"
""));
        up = new QPushButton(widget_4);
        up->setObjectName("up");
        up->setGeometry(QRect(130, 320, 101, 31));
        up->setMaximumSize(QSize(141, 16777215));
        up->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        up->setStyleSheet(QString::fromUtf8("/* Base QPushButton style */\n"
"QPushButton {\n"
"    background-color: #FFB43E;  /* Warm orange background */\n"
"    color: #FFFFFF;  /* White text */\n"
"    border: 2px solid #D98A23;  /* Slightly darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"    padding: 8px 16px;  /* Padding for a good button size */\n"
"    font-size: 14px;  /* Font size */\n"
"    font-weight: bold;  /* Bold text */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QPushButton:hover {\n"
"    background-color: #FFA726;  /* Lighter orange */\n"
"    border: 2px solid #E07A2C;  /* Slightly darker border */\n"
"}\n"
"\n"
"/* Pressed effect */\n"
"QPushButton:pressed {\n"
"    background-color: #FF9800;  /* Darker orange */\n"
"    border: 2px solid #C76A1B;  /* Even darker border */\n"
"}\n"
"\n"
"/* Disabled state */\n"
"QPushButton:disabled {\n"
"    background-color: #D9A76B;  /* Muted orange */\n"
"    color: #B0BEC5;  /* Muted text color */\n"
"    border: 2px solid #B8865B;  /* Softer border */\n"
"}\n"
""));
        affichage = new QWidget(nav);
        affichage->setObjectName("affichage");
        affichage->setGeometry(QRect(270, 10, 701, 451));
        tp = new QTableWidget(affichage);
        if (tp->columnCount() < 6)
            tp->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tp->setHorizontalHeaderItem(0, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tp->setHorizontalHeaderItem(1, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tp->setHorizontalHeaderItem(2, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        tp->setHorizontalHeaderItem(3, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        tp->setHorizontalHeaderItem(4, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        tp->setHorizontalHeaderItem(5, __qtablewidgetitem10);
        tp->setObjectName("tp");
        tp->setGeometry(QRect(0, 60, 601, 251));
        tp->setStyleSheet(QString::fromUtf8("QTableWidget {\n"
"    background-color: #f9f9f9;\n"
"    alternate-background-color: #f1f1f1;\n"
"    gridline-color: #d0d0d0;\n"
"    border: 1px solid #ccc;\n"
"    font-size: 14px;\n"
"    selection-background-color: #0078d7; /* Bleu Windows-like */\n"
"    selection-color: white;\n"
"}\n"
"\n"
"QHeaderView::section {\n"
"    background-color: #0078d7;\n"
"    color: white;\n"
"    padding: 4px;\n"
"    border: 1px solid #005a9e;\n"
"    font-weight: bold;\n"
"    text-align: left;\n"
"}\n"
"\n"
"QTableWidget::item {\n"
"    padding: 4px;\n"
"    border: 0px;\n"
"}\n"
"\n"
"QTableWidget::item:selected {\n"
"    background-color: #0078d7;\n"
"    color: white;\n"
"}\n"
"\n"
"QTableCornerButton::section {\n"
"    background-color: #0078d7;\n"
"    border: 1px solid #005a9e;\n"
"}\n"
"\n"
"QScrollBar:vertical {\n"
"    border: 1px solid #d0d0d0;\n"
"    background: #f1f1f1;\n"
"    width: 12px;\n"
"    margin: 0px 0px 0px 0px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical {\n"
"    background: #0078d7;\n"
"    m"
                        "in-height: 20px;\n"
"    border-radius: 4px;\n"
"}\n"
"\n"
"QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {\n"
"    background: none;\n"
"}\n"
"\n"
"QScrollBar:horizontal {\n"
"    border: 1px solid #d0d0d0;\n"
"    background: #f1f1f1;\n"
"    height: 12px;\n"
"    margin: 0px 0px 0px 0px;\n"
"}\n"
"\n"
"QScrollBar::handle:horizontal {\n"
"    background: #0078d7;\n"
"    min-width: 20px;\n"
"    border-radius: 4px;\n"
"}\n"
"\n"
"QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {\n"
"    background: none;\n"
"}\n"
""));
        ref = new QPushButton(affichage);
        ref->setObjectName("ref");
        ref->setGeometry(QRect(120, 20, 101, 31));
        ref->setMaximumSize(QSize(141, 16777215));
        ref->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        ref->setStyleSheet(QString::fromUtf8("/* Base QPushButton style */\n"
"QPushButton {\n"
"    background-color: #FFB43E;  /* Warm orange background */\n"
"    color: #FFFFFF;  /* White text */\n"
"    border: 2px solid #D98A23;  /* Slightly darker border */\n"
"    border-radius: 8px;  /* Rounded corners */\n"
"    padding: 8px 16px;  /* Padding for a good button size */\n"
"    font-size: 14px;  /* Font size */\n"
"    font-weight: bold;  /* Bold text */\n"
"}\n"
"\n"
"/* Hover effect */\n"
"QPushButton:hover {\n"
"    background-color: #FFA726;  /* Lighter orange */\n"
"    border: 2px solid #E07A2C;  /* Slightly darker border */\n"
"}\n"
"\n"
"/* Pressed effect */\n"
"QPushButton:pressed {\n"
"    background-color: #FF9800;  /* Darker orange */\n"
"    border: 2px solid #C76A1B;  /* Even darker border */\n"
"}\n"
"\n"
"/* Disabled state */\n"
"QPushButton:disabled {\n"
"    background-color: #D9A76B;  /* Muted orange */\n"
"    color: #B0BEC5;  /* Muted text color */\n"
"    border: 2px solid #B8865B;  /* Softer border */\n"
"}\n"
""));
        projet->setCentralWidget(centralwidget);

        retranslateUi(projet);

        stackedWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(projet);
    } // setupUi

    void retranslateUi(QMainWindow *projet)
    {
        projet->setWindowTitle(QCoreApplication::translate("projet", "projet", nullptr));
#if QT_CONFIG(tooltip)
        helpBtn->setToolTip(QCoreApplication::translate("projet", "Get help", nullptr));
#endif // QT_CONFIG(tooltip)
        helpBtn->setText(QCoreApplication::translate("projet", "long out", nullptr));
#if QT_CONFIG(tooltip)
        homeBtn->setToolTip(QCoreApplication::translate("projet", "Go Home", nullptr));
#endif // QT_CONFIG(tooltip)
        homeBtn->setText(QCoreApplication::translate("projet", "projet", nullptr));
#if QT_CONFIG(tooltip)
        dataBtn->setToolTip(QCoreApplication::translate("projet", "View data analysis", nullptr));
#endif // QT_CONFIG(tooltip)
        dataBtn->setText(QCoreApplication::translate("projet", " Constructions Sites", nullptr));
#if QT_CONFIG(tooltip)
        reportsBtn->setToolTip(QCoreApplication::translate("projet", "View reports", nullptr));
#endif // QT_CONFIG(tooltip)
        reportsBtn->setText(QCoreApplication::translate("projet", " Employees", nullptr));
#if QT_CONFIG(tooltip)
        graphsBtn->setToolTip(QCoreApplication::translate("projet", "View charts", nullptr));
#endif // QT_CONFIG(tooltip)
        graphsBtn->setText(QCoreApplication::translate("projet", " Clients", nullptr));
#if QT_CONFIG(tooltip)
        graphsBtn_3->setToolTip(QCoreApplication::translate("projet", "View charts", nullptr));
#endif // QT_CONFIG(tooltip)
        graphsBtn_3->setText(QCoreApplication::translate("projet", " Ressources", nullptr));
#if QT_CONFIG(tooltip)
        graphsBtn_2->setToolTip(QCoreApplication::translate("projet", "View charts", nullptr));
#endif // QT_CONFIG(tooltip)
        graphsBtn_2->setText(QCoreApplication::translate("projet", "  supplier", nullptr));
#if QT_CONFIG(tooltip)
        menuBtn->setToolTip(QCoreApplication::translate("projet", "Side Menu", nullptr));
#endif // QT_CONFIG(tooltip)
        menuBtn->setText(QString());
        label_3->setText(QCoreApplication::translate("projet", "Maquette+", nullptr));
        pushButton_3->setText(QString());
        mail->setText(QString());
        stat->setText(QString());
        pushButton_8->setText(QString());
        pushButton_7->setText(QString());
        pushButton_6->setText(QString());
        pushButton->setText(QString());
        lineEdit->setPlaceholderText(QCoreApplication::translate("projet", "   search....", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidget_2->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("projet", "nom", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidget_2->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("projet", "budget", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableWidget_2->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("projet", "date_deb", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableWidget_2->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("projet", "date_fin", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableWidget_2->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("projet", "satue", nullptr));
        pushButton_2->setText(QString());
        lineEdit_2->setPlaceholderText(QCoreApplication::translate("projet", "   search....", nullptr));
        label_21->setText(QCoreApplication::translate("projet", "<html><head/><body><p align=\"center\"><span style=\" font-size:16pt; font-weight:700;\">Mail</span></p></body></html>", nullptr));
        label_20->setText(QCoreApplication::translate("projet", "statue", nullptr));
        label_5->setText(QCoreApplication::translate("projet", "date_deb", nullptr));
#if QT_CONFIG(whatsthis)
        add->setWhatsThis(QCoreApplication::translate("projet", "<html><head/><body><p>ADD</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        add->setText(QCoreApplication::translate("projet", "ADD", nullptr));
        label_18->setText(QCoreApplication::translate("projet", "Nom", nullptr));
        label_17->setText(QCoreApplication::translate("projet", "date_fin", nullptr));
        label_19->setText(QCoreApplication::translate("projet", "Budjet", nullptr));
        label_15->setText(QCoreApplication::translate("projet", "<html><head/><body><p><span style=\" font-size:16pt; font-weight:700;\">ADD Projet</span></p><p align=\"center\"><br/></p></body></html>", nullptr));
        label_22->setText(QCoreApplication::translate("projet", "Id", nullptr));
#if QT_CONFIG(whatsthis)
        up->setWhatsThis(QCoreApplication::translate("projet", "<html><head/><body><p>ADD</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        up->setText(QCoreApplication::translate("projet", "ADD", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tp->horizontalHeaderItem(0);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("projet", "id", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tp->horizontalHeaderItem(1);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("projet", "nom", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tp->horizontalHeaderItem(2);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("projet", "budget", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = tp->horizontalHeaderItem(3);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("projet", "date_deb", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = tp->horizontalHeaderItem(4);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("projet", "date_fin", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = tp->horizontalHeaderItem(5);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("projet", "satue", nullptr));
#if QT_CONFIG(whatsthis)
        ref->setWhatsThis(QCoreApplication::translate("projet", "<html><head/><body><p>ADD</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        ref->setText(QCoreApplication::translate("projet", "ref", nullptr));
    } // retranslateUi

};

namespace Ui {
    class projet: public Ui_projet {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PROJET_H
