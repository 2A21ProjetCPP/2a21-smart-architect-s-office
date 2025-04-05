/********************************************************************************
** Form generated from reading UI file 'gchantier.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GCHANTIER_H
#define UI_GCHANTIER_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Gchantier
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QWidget *navbar;
    QGridLayout *gridLayout_2;
    QSpacerItem *horizontalSpacer;
    QLabel *label_2;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_5;
    QPushButton *pushButton_2;
    QPushButton *pushButton_6;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QSpacerItem *verticalSpacer;
    QSpacerItem *verticalSpacer_2;
    QLabel *label;
    QPushButton *pushButton_7;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QGridLayout *gridLayout;
    QWidget *holder;
    QHBoxLayout *horizontalLayout_2;
    QWidget *widget_2;
    QGridLayout *gridLayout_4;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_2;
    QSpacerItem *verticalSpacer_4;
    QLabel *label_4;
    QLineEdit *leName;
    QLabel *label_8;
    QLineEdit *lePriority;
    QLabel *label_5;
    QLineEdit *leLocation;
    QLabel *label_3;
    QLineEdit *leProjectId;
    QLabel *label_6;
    QPlainTextEdit *teDescription;
    QWidget *widget_4;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_7;
    QPushButton *addImage;
    QLabel *image;
    QSpacerItem *verticalSpacer_3;
    QWidget *widget_7;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *confirmButton;
    QPushButton *cancelButton;
    QWidget *widget_3;
    QWidget *widget_5;
    QVBoxLayout *verticalLayout_3;
    QWidget *widget_6;
    QHBoxLayout *horizontalLayout_4;
    QLineEdit *leSearch;
    QPushButton *pushButton_8;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pdfButton;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *sortButton;
    QTableView *chantierTable;
    QWidget *page_2;
    QGridLayout *gridLayout_3;
    QWidget *widget_8;
    QVBoxLayout *verticalLayout_4;
    QWidget *top;
    QWidget *widget_9;
    QVBoxLayout *verticalLayout_5;
    QTableView *todoTable;
    QWidget *widget_10;
    QHBoxLayout *horizontalLayout_6;
    QPushButton *clearButton;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *addButton;
    QWidget *bottom;

    void setupUi(QMainWindow *Gchantier)
    {
        if (Gchantier->objectName().isEmpty())
            Gchantier->setObjectName("Gchantier");
        Gchantier->resize(1858, 946);
        centralwidget = new QWidget(Gchantier);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        navbar = new QWidget(centralwidget);
        navbar->setObjectName("navbar");
        navbar->setMaximumSize(QSize(350, 16777215));
        navbar->setStyleSheet(QString::fromUtf8("#navbar{\n"
"background-color:#6d6d6d\n"
"}"));
        gridLayout_2 = new QGridLayout(navbar);
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout_2->setHorizontalSpacing(0);
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer = new QSpacerItem(350, 100, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::MinimumExpanding);

        gridLayout_2->addItem(horizontalSpacer, 2, 0, 1, 1);

        label_2 = new QLabel(navbar);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("font: 14pt \"Segoe Script\";\n"
"color:rgb(255, 170, 0);"));

        gridLayout_2->addWidget(label_2, 1, 0, 1, 1);

        widget = new QWidget(navbar);
        widget->setObjectName("widget");
        widget->setMinimumSize(QSize(0, 0));
        widget->setMaximumSize(QSize(16777215, 480));
        widget->setStyleSheet(QString::fromUtf8("QPushButton{\n"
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
"}"));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        pushButton = new QPushButton(widget);
        pushButton->setObjectName("pushButton");
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/new/prefix1/Assets/projectlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton->setIcon(icon);
        pushButton->setIconSize(QSize(30, 30));

        verticalLayout->addWidget(pushButton);

        pushButton_5 = new QPushButton(widget);
        pushButton_5->setObjectName("pushButton_5");
        pushButton_5->setStyleSheet(QString::fromUtf8("background-color:#929292"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/new/prefix1/Assets/planlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_5->setIcon(icon1);
        pushButton_5->setIconSize(QSize(30, 30));

        verticalLayout->addWidget(pushButton_5);

        pushButton_2 = new QPushButton(widget);
        pushButton_2->setObjectName("pushButton_2");
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/new/prefix1/Assets/employeeslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_2->setIcon(icon2);
        pushButton_2->setIconSize(QSize(30, 30));

        verticalLayout->addWidget(pushButton_2);

        pushButton_6 = new QPushButton(widget);
        pushButton_6->setObjectName("pushButton_6");
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/new/prefix1/Assets/clientslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_6->setIcon(icon3);
        pushButton_6->setIconSize(QSize(30, 30));

        verticalLayout->addWidget(pushButton_6);

        pushButton_3 = new QPushButton(widget);
        pushButton_3->setObjectName("pushButton_3");
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/new/prefix1/Assets/ressourceslogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_3->setIcon(icon4);
        pushButton_3->setIconSize(QSize(30, 30));

        verticalLayout->addWidget(pushButton_3);

        pushButton_4 = new QPushButton(widget);
        pushButton_4->setObjectName("pushButton_4");
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/new/prefix1/Assets/providerlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_4->setIcon(icon5);
        pushButton_4->setIconSize(QSize(30, 30));

        verticalLayout->addWidget(pushButton_4);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        gridLayout_2->addWidget(widget, 3, 0, 1, 1);

        verticalSpacer_2 = new QSpacerItem(350, 100, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::MinimumExpanding);

        gridLayout_2->addItem(verticalSpacer_2, 4, 0, 1, 1);

        label = new QLabel(navbar);
        label->setObjectName("label");
        label->setMinimumSize(QSize(100, 100));
        label->setMaximumSize(QSize(40, 40));
        label->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/Assets/logo.png")));
        label->setScaledContents(true);

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        pushButton_7 = new QPushButton(navbar);
        pushButton_7->setObjectName("pushButton_7");
        pushButton_7->setStyleSheet(QString::fromUtf8("QPushButton{\n"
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
"}"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/new/prefix1/Assets/logoutlogo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_7->setIcon(icon6);
        pushButton_7->setIconSize(QSize(30, 30));

        gridLayout_2->addWidget(pushButton_7, 5, 0, 1, 1);


        horizontalLayout->addWidget(navbar);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        page = new QWidget();
        page->setObjectName("page");
        gridLayout = new QGridLayout(page);
        gridLayout->setSpacing(0);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        holder = new QWidget(page);
        holder->setObjectName("holder");
        holder->setStyleSheet(QString::fromUtf8("background-color:#f5f5f5"));
        horizontalLayout_2 = new QHBoxLayout(holder);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        widget_2 = new QWidget(holder);
        widget_2->setObjectName("widget_2");
        widget_2->setMinimumSize(QSize(411, 0));
        widget_2->setMaximumSize(QSize(411, 16777215));
        gridLayout_4 = new QGridLayout(widget_2);
        gridLayout_4->setObjectName("gridLayout_4");
        groupBox = new QGroupBox(widget_2);
        groupBox->setObjectName("groupBox");
        groupBox->setMaximumSize(QSize(16777215, 781));
        groupBox->setStyleSheet(QString::fromUtf8("QGroupBox {\n"
"    font-size: 25px;\n"
"    font-weight: bold;\n"
"	color:black;\n"
"    padding: 10px;\n"
"    margin-top: 10px;\n"
"	background-color: none;\n"
"	border: 1px solid grey;\n"
"	border-radius: 20px;\n"
"}\n"
"\n"
"QGroupBox::title {\n"
"    subcontrol-position: top left; \n"
"    color: #FFB43E;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel {\n"
"    font-family: sans-serif;\n"
"    font-size: 16px;\n"
"    color: #333;  \n"
"	background-color: none;\n"
"}\n"
"\n"
"QLineEdit {\n"
"    font-family: \"Segoe UI\", \"Arial\", sans-serif;\n"
"    font-size: 14px;\n"
"    border: 2px solid #d1d1d1;\n"
"    border-radius: 6px;\n"
"    padding: 3px;\n"
"    background-color: #f7f7f7;\n"
"    selection-background-color: #3498db; \n"
"    color: #333;\n"
"    transition: border-color 0.3s ease-in-out;\n"
"	width: 250px\n"
"}\n"
"\n"
"\n"
"QLineEdit:hover {\n"
"    border: 2px solid #b0b0b0;\n"
"}\n"
"\n"
"\n"
"QLineEdit:focus {\n"
"    border: 2px solid #FFB43E;\n"
"    background-color: #ffffff;\n"
""
                        "}"));
        verticalLayout_2 = new QVBoxLayout(groupBox);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalSpacer_4 = new QSpacerItem(20, 60, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_4);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName("label_4");

        verticalLayout_2->addWidget(label_4);

        leName = new QLineEdit(groupBox);
        leName->setObjectName("leName");

        verticalLayout_2->addWidget(leName);

        label_8 = new QLabel(groupBox);
        label_8->setObjectName("label_8");

        verticalLayout_2->addWidget(label_8);

        lePriority = new QLineEdit(groupBox);
        lePriority->setObjectName("lePriority");
        lePriority->setEnabled(true);

        verticalLayout_2->addWidget(lePriority);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName("label_5");

        verticalLayout_2->addWidget(label_5);

        leLocation = new QLineEdit(groupBox);
        leLocation->setObjectName("leLocation");

        verticalLayout_2->addWidget(leLocation);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");

        verticalLayout_2->addWidget(label_3);

        leProjectId = new QLineEdit(groupBox);
        leProjectId->setObjectName("leProjectId");

        verticalLayout_2->addWidget(leProjectId);

        label_6 = new QLabel(groupBox);
        label_6->setObjectName("label_6");

        verticalLayout_2->addWidget(label_6);

        teDescription = new QPlainTextEdit(groupBox);
        teDescription->setObjectName("teDescription");
        teDescription->setMaximumSize(QSize(16777215, 159));
        teDescription->setStyleSheet(QString::fromUtf8("#teDescription {\n"
"    font-family: \"Segoe UI\", \"Arial\", sans-serif;\n"
"    font-size: 14px;\n"
"    border: 2px solid #d1d1d1;\n"
"    border-radius: 6px;\n"
"    padding: 3px;\n"
"    background-color: #f7f7f7;\n"
"    selection-background-color: #3498db; \n"
"    color: #333;\n"
"    transition: border-color 0.3s ease-in-out;\n"
"	width: 250px\n"
"}\n"
"\n"
"#teDescription:hover {\n"
"    border: 2px solid #b0b0b0;\n"
"}\n"
"\n"
"\n"
"#teDescription:focus {\n"
"    border: 2px solid #FFB43E;\n"
"    background-color: #ffffff;\n"
"}"));

        verticalLayout_2->addWidget(teDescription);

        widget_4 = new QWidget(groupBox);
        widget_4->setObjectName("widget_4");
        horizontalLayout_3 = new QHBoxLayout(widget_4);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_7 = new QLabel(widget_4);
        label_7->setObjectName("label_7");

        horizontalLayout_3->addWidget(label_7);

        addImage = new QPushButton(widget_4);
        addImage->setObjectName("addImage");
        addImage->setMaximumSize(QSize(40, 16777215));
        addImage->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color:none;\n"
"border:none;\n"
"color:black;\n"
"}"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/new/prefix1/Assets/add-image.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        addImage->setIcon(icon7);
        addImage->setIconSize(QSize(30, 30));

        horizontalLayout_3->addWidget(addImage);


        verticalLayout_2->addWidget(widget_4);

        image = new QLabel(groupBox);
        image->setObjectName("image");
        image->setMinimumSize(QSize(241, 191));
        image->setMaximumSize(QSize(16777215, 191));
        image->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    border: 3px solid #FFB43E;\n"
"    border-radius: 10px;\n"
"    background-color: #F8F8F8;\n"
"    color: #6D6D6D;\n"
"    qproperty-alignment: AlignCenter;\n"
"}"));

        verticalLayout_2->addWidget(image);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_3);

        widget_7 = new QWidget(groupBox);
        widget_7->setObjectName("widget_7");
        horizontalLayout_5 = new QHBoxLayout(widget_7);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        confirmButton = new QPushButton(widget_7);
        confirmButton->setObjectName("confirmButton");
        confirmButton->setMaximumSize(QSize(150, 16777215));
        confirmButton->setStyleSheet(QString::fromUtf8("QPushButton#confirmButton{\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    font: bold 14px \"Segoe UI\";\n"
"    border: 2px solid #E69A2D;\n"
"    border-radius: 8px;\n"
"    padding: 8px 16px;\n"
"    outline: none;\n"
"}\n"
"\n"
"QPushButton#confirmButton:hover {\n"
"    background-color: #E69A2D;\n"
"    border-color: #D68926;\n"
"}\n"
"\n"
"QPushButton#confirmButton:pressed {\n"
"    background-color: #D68926;\n"
"    border-color: #B57420;\n"
"    padding-top: 10px; \n"
"}\n"
"\n"
"QPushButton#confirmButton:disabled {\n"
"    background-color: #B0B0B0;\n"
"    border-color: #909090;\n"
"    color: #F0F0F0;\n"
"}"));

        horizontalLayout_5->addWidget(confirmButton);

        cancelButton = new QPushButton(widget_7);
        cancelButton->setObjectName("cancelButton");
        cancelButton->setMaximumSize(QSize(150, 16777215));
        cancelButton->setStyleSheet(QString::fromUtf8("QPushButton#cancelButton{\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    font: bold 14px \"Segoe UI\";\n"
"    border: 2px solid #E69A2D;\n"
"    border-radius: 8px;\n"
"    padding: 8px 16px;\n"
"    outline: none;\n"
"}\n"
"\n"
"QPushButton#cancelButton:hover {\n"
"    background-color: #E69A2D;\n"
"    border-color: #D68926;\n"
"}\n"
"\n"
"QPushButton#cancelButton:pressed {\n"
"    background-color: #D68926;\n"
"    border-color: #B57420;\n"
"    padding-top: 10px; \n"
"}\n"
"\n"
"QPushButton#cancelButton:disabled {\n"
"    background-color: #B0B0B0;\n"
"    border-color: #909090;\n"
"    color: #F0F0F0;\n"
"}"));

        horizontalLayout_5->addWidget(cancelButton);


        verticalLayout_2->addWidget(widget_7);


        gridLayout_4->addWidget(groupBox, 0, 0, 1, 1);


        horizontalLayout_2->addWidget(widget_2);

        widget_3 = new QWidget(holder);
        widget_3->setObjectName("widget_3");
        widget_5 = new QWidget(widget_3);
        widget_5->setObjectName("widget_5");
        widget_5->setGeometry(QRect(0, 90, 1080, 421));
        widget_5->setMaximumSize(QSize(1080, 421));
        verticalLayout_3 = new QVBoxLayout(widget_5);
        verticalLayout_3->setObjectName("verticalLayout_3");
        widget_6 = new QWidget(widget_5);
        widget_6->setObjectName("widget_6");
        widget_6->setMaximumSize(QSize(1080, 58));
        horizontalLayout_4 = new QHBoxLayout(widget_6);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        leSearch = new QLineEdit(widget_6);
        leSearch->setObjectName("leSearch");
        leSearch->setMaximumSize(QSize(300, 16777215));
        leSearch->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"    font-family: \"Segoe UI\", \"Arial\", sans-serif;\n"
"    font-size: 14px;\n"
"    border: 2px solid #d1d1d1;\n"
"    border-radius: 6px;\n"
"    padding: 3px;\n"
"    background-color: #f7f7f7;\n"
"    selection-background-color: #3498db; \n"
"    color: #333;\n"
"    transition: border-color 0.3s ease-in-out;\n"
"	width: 250px\n"
"}\n"
"\n"
"QLineEdit:hover {\n"
"    border: 2px solid #b0b0b0;\n"
"}\n"
"\n"
"\n"
"QLineEdit:focus {\n"
"    border: 2px solid #FFB43E;\n"
"    background-color: #ffffff;\n"
"}"));

        horizontalLayout_4->addWidget(leSearch);

        pushButton_8 = new QPushButton(widget_6);
        pushButton_8->setObjectName("pushButton_8");
        pushButton_8->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color:none;\n"
"border:none;\n"
"}"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/new/prefix1/Assets/search.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_8->setIcon(icon8);
        pushButton_8->setIconSize(QSize(40, 40));

        horizontalLayout_4->addWidget(pushButton_8);

        horizontalSpacer_2 = new QSpacerItem(100, 20, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        pdfButton = new QPushButton(widget_6);
        pdfButton->setObjectName("pdfButton");
        pdfButton->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color:none;\n"
"border:none;\n"
"}"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/new/prefix1/Assets/pdf.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pdfButton->setIcon(icon9);
        pdfButton->setIconSize(QSize(40, 40));

        horizontalLayout_4->addWidget(pdfButton);

        horizontalSpacer_3 = new QSpacerItem(100, 20, QSizePolicy::Policy::MinimumExpanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_3);

        sortButton = new QPushButton(widget_6);
        sortButton->setObjectName("sortButton");
        sortButton->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color:none;\n"
"border:none;\n"
"}"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/new/prefix1/Assets/sort.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        sortButton->setIcon(icon10);
        sortButton->setIconSize(QSize(40, 40));

        horizontalLayout_4->addWidget(sortButton);


        verticalLayout_3->addWidget(widget_6);

        chantierTable = new QTableView(widget_5);
        chantierTable->setObjectName("chantierTable");
        chantierTable->setMaximumSize(QSize(1062, 339));
        chantierTable->setStyleSheet(QString::fromUtf8("QTableView {\n"
"    gridline-color: #d1d1d1;\n"
"    font-size: 14px;\n"
"    color: #6D6D6D;\n"
"    background-color: #f7f7f7;\n"
"}\n"
"\n"
"QHeaderView::section {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    padding: 4px;\n"
"}\n"
"\n"
"QTableView::item:selected {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"}"));
        chantierTable->horizontalHeader()->setMinimumSectionSize(50);
        chantierTable->horizontalHeader()->setDefaultSectionSize(150);

        verticalLayout_3->addWidget(chantierTable);


        horizontalLayout_2->addWidget(widget_3);


        gridLayout->addWidget(holder, 0, 0, 1, 1);

        stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        gridLayout_3 = new QGridLayout(page_2);
        gridLayout_3->setSpacing(0);
        gridLayout_3->setObjectName("gridLayout_3");
        gridLayout_3->setContentsMargins(0, 0, 0, 0);
        widget_8 = new QWidget(page_2);
        widget_8->setObjectName("widget_8");
        verticalLayout_4 = new QVBoxLayout(widget_8);
        verticalLayout_4->setSpacing(0);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(0, 0, 0, 0);
        top = new QWidget(widget_8);
        top->setObjectName("top");
        widget_9 = new QWidget(top);
        widget_9->setObjectName("widget_9");
        widget_9->setGeometry(QRect(10, 19, 1401, 451));
        verticalLayout_5 = new QVBoxLayout(widget_9);
        verticalLayout_5->setObjectName("verticalLayout_5");
        todoTable = new QTableView(widget_9);
        todoTable->setObjectName("todoTable");
        todoTable->setStyleSheet(QString::fromUtf8("QTableView {\n"
"    gridline-color: #d1d1d1;\n"
"    font-size: 14px;\n"
"    color: #6D6D6D;\n"
"    background-color: #f7f7f7;\n"
"}\n"
"\n"
"QHeaderView::section {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"    padding: 4px;\n"
"}\n"
"\n"
"QTableView::item:selected {\n"
"    background-color: #FFB43E;\n"
"    color: white;\n"
"}"));
        todoTable->horizontalHeader()->setDefaultSectionSize(300);

        verticalLayout_5->addWidget(todoTable);

        widget_10 = new QWidget(widget_9);
        widget_10->setObjectName("widget_10");
        horizontalLayout_6 = new QHBoxLayout(widget_10);
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        clearButton = new QPushButton(widget_10);
        clearButton->setObjectName("clearButton");
        clearButton->setStyleSheet(QString::fromUtf8("QPushButton#clearButton {\n"
"    background-color: #FF4D4D; /* Red instead of #FFB43E */\n"
"    color: white;\n"
"    font: bold 14px \"Segoe UI\";\n"
"    border: 2px solid #E60000; /* Darker red instead of #E69A2D */\n"
"    border-radius: 8px;\n"
"    padding: 8px 16px;\n"
"    outline: none;\n"
"}\n"
"\n"
"QPushButton#clearButton:hover {\n"
"    background-color: #E60000; /* Darker red instead of #E69A2D */\n"
"    border-color: #CC0000; /* Deeper red instead of #D68926 */\n"
"}\n"
"\n"
"QPushButton#clearButton:pressed {\n"
"    background-color: #CC0000; /* Deeper red instead of #D68926 */\n"
"    border-color: #990000; /* Dark red instead of #B57420 */\n"
"    padding-top: 10px; \n"
"}\n"
"\n"
"QPushButton#clearButton:disabled {\n"
"    background-color: #B0B0B0;\n"
"    border-color: #909090;\n"
"    color: #F0F0F0;\n"
"}"));

        horizontalLayout_6->addWidget(clearButton);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_4);

        addButton = new QPushButton(widget_10);
        addButton->setObjectName("addButton");
        addButton->setStyleSheet(QString::fromUtf8("QPushButton#addButton {\n"
"    background-color: #34C759; /* Green instead of #FF4D4D */\n"
"    color: white;\n"
"    font: bold 14px \"Segoe UI\";\n"
"    border: 2px solid #2DB44A; /* Darker green instead of #E60000 */\n"
"    border-radius: 8px;\n"
"    padding: 8px 16px;\n"
"    outline: none;\n"
"}\n"
"\n"
"QPushButton#addButton:hover {\n"
"    background-color: #2DB44A; /* Darker green instead of #E60000 */\n"
"    border-color: #259C3B; /* Deeper green instead of #CC0000 */\n"
"}\n"
"\n"
"QPushButton#addButton:pressed {\n"
"    background-color: #259C3B; /* Deeper green instead of #CC0000 */\n"
"    border-color: #1C7A2E; /* Dark green instead of #990000 */\n"
"    padding-top: 10px; \n"
"}\n"
"\n"
"QPushButton#addButton:disabled {\n"
"    background-color: #B0B0B0;\n"
"    border-color: #909090;\n"
"    color: #F0F0F0;\n"
"}"));

        horizontalLayout_6->addWidget(addButton);


        verticalLayout_5->addWidget(widget_10);


        verticalLayout_4->addWidget(top);

        bottom = new QWidget(widget_8);
        bottom->setObjectName("bottom");

        verticalLayout_4->addWidget(bottom);


        gridLayout_3->addWidget(widget_8, 0, 0, 1, 1);

        stackedWidget->addWidget(page_2);

        horizontalLayout->addWidget(stackedWidget);

        Gchantier->setCentralWidget(centralwidget);

        retranslateUi(Gchantier);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Gchantier);
    } // setupUi

    void retranslateUi(QMainWindow *Gchantier)
    {
        Gchantier->setWindowTitle(QCoreApplication::translate("Gchantier", "Gchantier", nullptr));
        label_2->setText(QCoreApplication::translate("Gchantier", "Maquette +", nullptr));
        pushButton->setText(QCoreApplication::translate("Gchantier", "Projects", nullptr));
        pushButton_5->setText(QCoreApplication::translate("Gchantier", "Construction Sites", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Gchantier", "Employees", nullptr));
        pushButton_6->setText(QCoreApplication::translate("Gchantier", "Clients", nullptr));
        pushButton_3->setText(QCoreApplication::translate("Gchantier", "Ressources", nullptr));
        pushButton_4->setText(QCoreApplication::translate("Gchantier", "Supplier", nullptr));
        label->setText(QString());
        pushButton_7->setText(QCoreApplication::translate("Gchantier", "Log Out", nullptr));
        groupBox->setTitle(QCoreApplication::translate("Gchantier", "Add ConstructionSite", nullptr));
        label_4->setText(QCoreApplication::translate("Gchantier", "Construction Name", nullptr));
        label_8->setText(QCoreApplication::translate("Gchantier", "Priority", nullptr));
        label_5->setText(QCoreApplication::translate("Gchantier", "Location", nullptr));
        label_3->setText(QCoreApplication::translate("Gchantier", "Project ID", nullptr));
        label_6->setText(QCoreApplication::translate("Gchantier", "Description", nullptr));
        label_7->setText(QCoreApplication::translate("Gchantier", "Blueprint", nullptr));
        addImage->setText(QString());
        image->setText(QString());
        confirmButton->setText(QCoreApplication::translate("Gchantier", "confirm", nullptr));
        cancelButton->setText(QCoreApplication::translate("Gchantier", "cancel", nullptr));
        leSearch->setPlaceholderText(QCoreApplication::translate("Gchantier", "Search for construction site ...", nullptr));
        pushButton_8->setText(QString());
        pdfButton->setText(QString());
        sortButton->setText(QString());
        clearButton->setText(QCoreApplication::translate("Gchantier", "clear", nullptr));
        addButton->setText(QCoreApplication::translate("Gchantier", "add", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Gchantier: public Ui_Gchantier {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GCHANTIER_H
