/********************************************************************************
** Form generated from reading UI file 'login.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGIN_H
#define UI_LOGIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_login
{
public:
    QHBoxLayout *horizontalLayout;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QHBoxLayout *horizontalLayout_2;
    QWidget *widget;
    QGridLayout *gridLayout;
    QWidget *widget_3;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLabel *label_5;
    QLineEdit *leEmail;
    QLabel *label_3;
    QLineEdit *leMdp;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *confirmButton;
    QPushButton *forgot;
    QWidget *page_2;

    void setupUi(QWidget *login)
    {
        if (login->objectName().isEmpty())
            login->setObjectName("login");
        login->resize(1477, 838);
        horizontalLayout = new QHBoxLayout(login);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        stackedWidget = new QStackedWidget(login);
        stackedWidget->setObjectName("stackedWidget");
        page = new QWidget();
        page->setObjectName("page");
        page->setStyleSheet(QString::fromUtf8("\n"
"#page{\n"
"	background-color : white;\n"
"	color : black;\n"
"}"));
        horizontalLayout_2 = new QHBoxLayout(page);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        widget = new QWidget(page);
        widget->setObjectName("widget");
        gridLayout = new QGridLayout(widget);
        gridLayout->setSpacing(0);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        widget_3 = new QWidget(widget);
        widget_3->setObjectName("widget_3");
        widget_3->setMinimumSize(QSize(400, 300));
        widget_3->setMaximumSize(QSize(700, 400));
        widget_3->setStyleSheet(QString::fromUtf8("#widget_3{\n"
"	background-color: #F5F5F5;  \n"
"    border-radius: 15px;  \n"
"    padding: 15px;\n"
"    border: 1px solid #b0b0b0;\n"
"}\n"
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
"}\n"
""));
        verticalLayout = new QVBoxLayout(widget_3);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(widget_3);
        label->setObjectName("label");
        label->setMaximumSize(QSize(16777215, 70));
        QFont font;
        font.setPointSize(40);
        label->setFont(font);
        label->setStyleSheet(QString::fromUtf8("color : black;\n"
"text-align : center;"));
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(label);

        label_5 = new QLabel(widget_3);
        label_5->setObjectName("label_5");
        label_5->setMaximumSize(QSize(16777215, 21));
        QFont font1;
        font1.setPointSize(15);
        label_5->setFont(font1);
        label_5->setStyleSheet(QString::fromUtf8("color : black;\n"
""));

        verticalLayout->addWidget(label_5);

        leEmail = new QLineEdit(widget_3);
        leEmail->setObjectName("leEmail");
        leEmail->setMinimumSize(QSize(0, 40));
        leEmail->setStyleSheet(QString::fromUtf8(""));

        verticalLayout->addWidget(leEmail);

        label_3 = new QLabel(widget_3);
        label_3->setObjectName("label_3");
        label_3->setMaximumSize(QSize(16777215, 21));
        label_3->setFont(font1);
        label_3->setStyleSheet(QString::fromUtf8("color : black;"));

        verticalLayout->addWidget(label_3);

        leMdp = new QLineEdit(widget_3);
        leMdp->setObjectName("leMdp");
        leMdp->setMinimumSize(QSize(0, 40));
        leMdp->setEchoMode(QLineEdit::EchoMode::Password);

        verticalLayout->addWidget(leMdp);

        widget_2 = new QWidget(widget_3);
        widget_2->setObjectName("widget_2");
        widget_2->setMaximumSize(QSize(16777205, 80));
        horizontalLayout_3 = new QHBoxLayout(widget_2);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        confirmButton = new QPushButton(widget_2);
        confirmButton->setObjectName("confirmButton");
        confirmButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        confirmButton->setStyleSheet(QString::fromUtf8("QPushButton#confirmButton {\n"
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
"    padding-top: 10px; /* Slight press effect */\n"
"}\n"
"\n"
"QPushButton#confirmButton:disabled {\n"
"    background-color: #B0B0B0;\n"
"    border-color: #909090;\n"
"    color: #F0F0F0;\n"
"}\n"
""));

        horizontalLayout_3->addWidget(confirmButton);

        forgot = new QPushButton(widget_2);
        forgot->setObjectName("forgot");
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

        horizontalLayout_3->addWidget(forgot);


        verticalLayout->addWidget(widget_2);


        gridLayout->addWidget(widget_3, 0, 0, 1, 1);


        horizontalLayout_2->addWidget(widget);

        stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        stackedWidget->addWidget(page_2);

        horizontalLayout->addWidget(stackedWidget);


        retranslateUi(login);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(login);
    } // setupUi

    void retranslateUi(QWidget *login)
    {
        login->setWindowTitle(QCoreApplication::translate("login", "Form", nullptr));
        label->setText(QCoreApplication::translate("login", "Bienvenue", nullptr));
        label_5->setText(QCoreApplication::translate("login", "Email", nullptr));
        label_3->setText(QCoreApplication::translate("login", "Mot de passe", nullptr));
        confirmButton->setText(QCoreApplication::translate("login", "Connecter", nullptr));
        forgot->setText(QCoreApplication::translate("login", "mot de passe oublier", nullptr));
    } // retranslateUi

};

namespace Ui {
    class login: public Ui_login {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGIN_H
