#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "calculator.h" // 完全使用你提供的头文件

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 计算器基础按钮交互插槽
    void on_calcButton_clicked();
    void on_btnClear_clicked();
    void on_btnBackspace_clicked();

    // 6大课设展示按钮
    void on_btnTokens_clicked();
    void on_btnParseTree_clicked();
    void on_btnLog_clicked();
    void on_btnQuad_clicked();
    void on_btnSymbolTable_clicked();
    void on_btnErrors_clicked();

private:
    Ui::MainWindow *ui;
    Calculator *calc;         // 维护全局唯一实例，实现符号表持久化记忆
    QString lastCompiledCode; // 防止重复点击导致重复计算的执行锁

    void runCompilePipeline();

    // 前端辅助函数：递归读取你底层的 ASTNode 并转化为带缩进的字符串
    QString generateASTString(ASTNode* node, int depth);
};
#endif // MAINWINDOW_H