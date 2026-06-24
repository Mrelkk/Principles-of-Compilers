/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QWidget *widgetRight;
    QVBoxLayout *verticalLayout_3;
    QGridLayout *gridLayout_2;
    QPushButton *btnTokens;
    QPushButton *btnParseTree;
    QPushButton *btnLog;
    QPushButton *btnQuad;
    QPushButton *btnSymbolTable;
    QPushButton *btnErrors;
    QTabWidget *outputTabWidget;
    QWidget *tab;
    QHBoxLayout *horizontalLayout;
    QTableWidget *tableLexical;
    QWidget *tab_2;
    QHBoxLayout *horizontalLayout_2;
    QTextEdit *treeTextEdit;
    QWidget *tab_3;
    QHBoxLayout *horizontalLayout_3;
    QTextEdit *logTextEdit;
    QWidget *tab_4;
    QHBoxLayout *horizontalLayout_4;
    QTableWidget *tableQuad;
    QWidget *tab_5;
    QHBoxLayout *horizontalLayout_5;
    QTableWidget *tableSymbols;
    QWidget *widgetLeft;
    QVBoxLayout *verticalLayout;
    QLineEdit *inputLineEdit;
    QGridLayout *gridLayout;
    QPushButton *btnBackspace;
    QPushButton *pushButton_3;
    QPushButton *pushButton_6;
    QPushButton *pushButton_5;
    QPushButton *pushButton;
    QPushButton *pushButton_4;
    QPushButton *pushButton_2;
    QPushButton *btnClear;
    QPushButton *pushButton_9;
    QPushButton *pushButton_10;
    QPushButton *pushButton_11;
    QPushButton *pushButton_12;
    QPushButton *pushButton_13;
    QPushButton *pushButton_14;
    QPushButton *pushButton_15;
    QPushButton *pushButton_16;
    QPushButton *pushButton_17;
    QPushButton *pushButton_18;
    QPushButton *pushButton_19;
    QPushButton *pushButton_20;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(692, 602);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        widgetRight = new QWidget(centralwidget);
        widgetRight->setObjectName("widgetRight");
        verticalLayout_3 = new QVBoxLayout(widgetRight);
        verticalLayout_3->setObjectName("verticalLayout_3");
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName("gridLayout_2");
        btnTokens = new QPushButton(widgetRight);
        btnTokens->setObjectName("btnTokens");

        gridLayout_2->addWidget(btnTokens, 0, 0, 1, 1);

        btnParseTree = new QPushButton(widgetRight);
        btnParseTree->setObjectName("btnParseTree");

        gridLayout_2->addWidget(btnParseTree, 0, 1, 1, 1);

        btnLog = new QPushButton(widgetRight);
        btnLog->setObjectName("btnLog");

        gridLayout_2->addWidget(btnLog, 0, 2, 1, 1);

        btnQuad = new QPushButton(widgetRight);
        btnQuad->setObjectName("btnQuad");

        gridLayout_2->addWidget(btnQuad, 1, 0, 1, 1);

        btnSymbolTable = new QPushButton(widgetRight);
        btnSymbolTable->setObjectName("btnSymbolTable");

        gridLayout_2->addWidget(btnSymbolTable, 1, 1, 1, 1);

        btnErrors = new QPushButton(widgetRight);
        btnErrors->setObjectName("btnErrors");

        gridLayout_2->addWidget(btnErrors, 1, 2, 1, 1);


        verticalLayout_3->addLayout(gridLayout_2);

        outputTabWidget = new QTabWidget(widgetRight);
        outputTabWidget->setObjectName("outputTabWidget");
        tab = new QWidget();
        tab->setObjectName("tab");
        horizontalLayout = new QHBoxLayout(tab);
        horizontalLayout->setObjectName("horizontalLayout");
        tableLexical = new QTableWidget(tab);
        tableLexical->setObjectName("tableLexical");

        horizontalLayout->addWidget(tableLexical);

        outputTabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        horizontalLayout_2 = new QHBoxLayout(tab_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        treeTextEdit = new QTextEdit(tab_2);
        treeTextEdit->setObjectName("treeTextEdit");

        horizontalLayout_2->addWidget(treeTextEdit);

        outputTabWidget->addTab(tab_2, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName("tab_3");
        horizontalLayout_3 = new QHBoxLayout(tab_3);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        logTextEdit = new QTextEdit(tab_3);
        logTextEdit->setObjectName("logTextEdit");

        horizontalLayout_3->addWidget(logTextEdit);

        outputTabWidget->addTab(tab_3, QString());
        tab_4 = new QWidget();
        tab_4->setObjectName("tab_4");
        horizontalLayout_4 = new QHBoxLayout(tab_4);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        tableQuad = new QTableWidget(tab_4);
        tableQuad->setObjectName("tableQuad");

        horizontalLayout_4->addWidget(tableQuad);

        outputTabWidget->addTab(tab_4, QString());
        tab_5 = new QWidget();
        tab_5->setObjectName("tab_5");
        horizontalLayout_5 = new QHBoxLayout(tab_5);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        tableSymbols = new QTableWidget(tab_5);
        tableSymbols->setObjectName("tableSymbols");

        horizontalLayout_5->addWidget(tableSymbols);

        outputTabWidget->addTab(tab_5, QString());

        verticalLayout_3->addWidget(outputTabWidget);


        verticalLayout_2->addWidget(widgetRight);

        widgetLeft = new QWidget(centralwidget);
        widgetLeft->setObjectName("widgetLeft");
        verticalLayout = new QVBoxLayout(widgetLeft);
        verticalLayout->setObjectName("verticalLayout");
        inputLineEdit = new QLineEdit(widgetLeft);
        inputLineEdit->setObjectName("inputLineEdit");
        QFont font;
        font.setPointSize(14);
        inputLineEdit->setFont(font);

        verticalLayout->addWidget(inputLineEdit);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        btnBackspace = new QPushButton(widgetLeft);
        btnBackspace->setObjectName("btnBackspace");

        gridLayout->addWidget(btnBackspace, 0, 2, 1, 1);

        pushButton_3 = new QPushButton(widgetLeft);
        pushButton_3->setObjectName("pushButton_3");

        gridLayout->addWidget(pushButton_3, 3, 0, 1, 1);

        pushButton_6 = new QPushButton(widgetLeft);
        pushButton_6->setObjectName("pushButton_6");

        gridLayout->addWidget(pushButton_6, 0, 1, 1, 1);

        pushButton_5 = new QPushButton(widgetLeft);
        pushButton_5->setObjectName("pushButton_5");

        gridLayout->addWidget(pushButton_5, 1, 0, 1, 1);

        pushButton = new QPushButton(widgetLeft);
        pushButton->setObjectName("pushButton");

        gridLayout->addWidget(pushButton, 0, 0, 1, 1);

        pushButton_4 = new QPushButton(widgetLeft);
        pushButton_4->setObjectName("pushButton_4");

        gridLayout->addWidget(pushButton_4, 2, 0, 1, 1);

        pushButton_2 = new QPushButton(widgetLeft);
        pushButton_2->setObjectName("pushButton_2");

        gridLayout->addWidget(pushButton_2, 4, 0, 1, 1);

        btnClear = new QPushButton(widgetLeft);
        btnClear->setObjectName("btnClear");

        gridLayout->addWidget(btnClear, 0, 3, 1, 1);

        pushButton_9 = new QPushButton(widgetLeft);
        pushButton_9->setObjectName("pushButton_9");

        gridLayout->addWidget(pushButton_9, 1, 1, 1, 1);

        pushButton_10 = new QPushButton(widgetLeft);
        pushButton_10->setObjectName("pushButton_10");

        gridLayout->addWidget(pushButton_10, 1, 2, 1, 1);

        pushButton_11 = new QPushButton(widgetLeft);
        pushButton_11->setObjectName("pushButton_11");

        gridLayout->addWidget(pushButton_11, 1, 3, 1, 1);

        pushButton_12 = new QPushButton(widgetLeft);
        pushButton_12->setObjectName("pushButton_12");

        gridLayout->addWidget(pushButton_12, 2, 1, 1, 1);

        pushButton_13 = new QPushButton(widgetLeft);
        pushButton_13->setObjectName("pushButton_13");

        gridLayout->addWidget(pushButton_13, 2, 2, 1, 1);

        pushButton_14 = new QPushButton(widgetLeft);
        pushButton_14->setObjectName("pushButton_14");

        gridLayout->addWidget(pushButton_14, 2, 3, 1, 1);

        pushButton_15 = new QPushButton(widgetLeft);
        pushButton_15->setObjectName("pushButton_15");

        gridLayout->addWidget(pushButton_15, 3, 1, 1, 1);

        pushButton_16 = new QPushButton(widgetLeft);
        pushButton_16->setObjectName("pushButton_16");

        gridLayout->addWidget(pushButton_16, 3, 2, 1, 1);

        pushButton_17 = new QPushButton(widgetLeft);
        pushButton_17->setObjectName("pushButton_17");

        gridLayout->addWidget(pushButton_17, 3, 3, 1, 1);

        pushButton_18 = new QPushButton(widgetLeft);
        pushButton_18->setObjectName("pushButton_18");

        gridLayout->addWidget(pushButton_18, 4, 1, 1, 1);

        pushButton_19 = new QPushButton(widgetLeft);
        pushButton_19->setObjectName("pushButton_19");

        gridLayout->addWidget(pushButton_19, 4, 2, 1, 1);

        pushButton_20 = new QPushButton(widgetLeft);
        pushButton_20->setObjectName("pushButton_20");

        gridLayout->addWidget(pushButton_20, 4, 3, 1, 1);


        verticalLayout->addLayout(gridLayout);


        verticalLayout_2->addWidget(widgetLeft);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 692, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        outputTabWidget->setCurrentIndex(4);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnTokens->setText(QCoreApplication::translate("MainWindow", "1. \350\276\223\345\207\272\344\272\214\345\205\203\345\274\217", nullptr));
        btnParseTree->setText(QCoreApplication::translate("MainWindow", "2. \350\276\223\345\207\272\350\257\255\346\263\225\346\240\221", nullptr));
        btnLog->setText(QCoreApplication::translate("MainWindow", "3. \347\212\266\346\200\201\346\240\210\345\210\206\346\236\220\350\277\207\347\250\213", nullptr));
        btnQuad->setText(QCoreApplication::translate("MainWindow", "4. \350\276\223\345\207\272\345\233\233\345\205\203\345\274\217", nullptr));
        btnSymbolTable->setText(QCoreApplication::translate("MainWindow", "5. \346\237\245\347\234\213\347\254\246\345\217\267\350\241\250", nullptr));
        btnErrors->setText(QCoreApplication::translate("MainWindow", "6. \346\237\245\347\234\213\351\224\231\350\257\257\344\277\241\346\201\257", nullptr));
        outputTabWidget->setTabText(outputTabWidget->indexOf(tab), QCoreApplication::translate("MainWindow", "\344\272\214\345\205\203\345\274\217\345\272\217\345\210\227", nullptr));
        outputTabWidget->setTabText(outputTabWidget->indexOf(tab_2), QCoreApplication::translate("MainWindow", "\350\257\255\346\263\225\346\264\276\347\224\237\346\240\221", nullptr));
        outputTabWidget->setTabText(outputTabWidget->indexOf(tab_3), QCoreApplication::translate("MainWindow", "\347\212\266\346\200\201\346\240\210\346\216\250\345\257\274\346\227\245\345\277\227", nullptr));
        outputTabWidget->setTabText(outputTabWidget->indexOf(tab_4), QCoreApplication::translate("MainWindow", "\344\270\255\351\227\264\345\233\233\345\205\203\345\274\217", nullptr));
        outputTabWidget->setTabText(outputTabWidget->indexOf(tab_5), QCoreApplication::translate("MainWindow", "\350\277\220\350\241\214\346\234\237\347\254\246\345\217\267\350\241\250", nullptr));
        btnBackspace->setText(QCoreApplication::translate("MainWindow", "\351\200\200\346\240\274", nullptr));
        pushButton_3->setText(QCoreApplication::translate("MainWindow", "1", nullptr));
        pushButton_6->setText(QCoreApplication::translate("MainWindow", ")", nullptr));
        pushButton_5->setText(QCoreApplication::translate("MainWindow", "7", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "(", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWindow", "4", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
        pushButton_9->setText(QCoreApplication::translate("MainWindow", "8", nullptr));
        pushButton_10->setText(QCoreApplication::translate("MainWindow", "9", nullptr));
        pushButton_11->setText(QCoreApplication::translate("MainWindow", "/", nullptr));
        pushButton_12->setText(QCoreApplication::translate("MainWindow", "5", nullptr));
        pushButton_13->setText(QCoreApplication::translate("MainWindow", "6", nullptr));
        pushButton_14->setText(QCoreApplication::translate("MainWindow", "*", nullptr));
        pushButton_15->setText(QCoreApplication::translate("MainWindow", "2", nullptr));
        pushButton_16->setText(QCoreApplication::translate("MainWindow", "3", nullptr));
        pushButton_17->setText(QCoreApplication::translate("MainWindow", "-", nullptr));
        pushButton_18->setText(QCoreApplication::translate("MainWindow", "id", nullptr));
        pushButton_19->setText(QCoreApplication::translate("MainWindow", "+", nullptr));
        pushButton_20->setText(QCoreApplication::translate("MainWindow", ".", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
