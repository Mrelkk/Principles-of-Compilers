#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QMessageBox>
#include <QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 【核心】实例化你的计算器引擎。整个程序生命周期只 new 一次，保留符号表记忆
    calc = new Calculator();
    lastCompiledCode = "";

    // 1. 初始化报表控件头字段名称
    ui->tableLexical->setColumnCount(3);
    ui->tableLexical->setHorizontalHeaderLabels({"序号", "种别码", "属性内容"});

    ui->tableQuad->setColumnCount(5);
    ui->tableQuad->setHorizontalHeaderLabels({"序号ID", "操作符OP", "变量ARG1", "变量ARG2", "目标RESULT"});

    ui->tableSymbols->setColumnCount(2);
    ui->tableSymbols->setHorizontalHeaderLabels({"符号(标识符名)", "运行期系统值"});

    // 2. 动态绑定键盘
    QList<QPushButton*> calcButtons = this->findChildren<QPushButton*>();
    for(QPushButton* btn : calcButtons) {
        QString txt = btn->text();
        if(txt != "退格" && txt != "清空" && !txt.contains("输出") && !txt.contains("查看") && !txt.contains("状态栈")) {
            connect(btn, &QPushButton::clicked, this, &MainWindow::on_calcButton_clicked);
        }
    }

    QPushButton* btnClear = this->findChild<QPushButton*>("btnClear");
    QPushButton* btnBackspace = this->findChild<QPushButton*>("btnBackspace");
    if(btnClear) connect(btnClear, &QPushButton::clicked, this, &MainWindow::on_btnClear_clicked);
    if(btnBackspace) connect(btnBackspace, &QPushButton::clicked, this, &MainWindow::on_btnBackspace_clicked);
}

MainWindow::~MainWindow() {
    delete calc; // 释放你的引擎
    delete ui;
}

// ---------------- UI 输入控制逻辑 ----------------
void MainWindow::on_calcButton_clicked() {
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if(button) {
        QString textToAppend = button->text();
        // 遇到 id 时，在两端加空格以便你的分词器（tookenize）更好处理
        if(textToAppend == "id") textToAppend = " id ";
        ui->inputLineEdit->setText(ui->inputLineEdit->text() + textToAppend);
    }
}

void MainWindow::on_btnClear_clicked() {
    ui->inputLineEdit->clear();
    lastCompiledCode = ""; // 清空时解除执行锁
}

void MainWindow::on_btnBackspace_clicked() {
    QString currentText = ui->inputLineEdit->text();
    if(!currentText.isEmpty()) {
        currentText.chop(1);
        ui->inputLineEdit->setText(currentText);
    }
}

// ---------------- 核心编译管线驱动 ----------------
void MainWindow::runCompilePipeline() {
    QString code = ui->inputLineEdit->text();
    if(code.isEmpty()) return;

    // 安全锁：如果输入的算式没变，就不重复执行，防止诸如 a=a+1 被重复累加！
    if(code == lastCompiledCode) return;
    lastCompiledCode = code;

    // 完全使用你的 API 接口驱动
    calc->setInput(code.toStdString());
    calc->run();
}

// ---------------- 功能一：输出二元式 ----------------
void MainWindow::on_btnTokens_clicked() {
    runCompilePipeline();
    vector<Token> tokens = calc->getTokens();

    ui->tableLexical->setRowCount(tokens.size());
    for(int i = 0; i < (int)tokens.size(); ++i) {
        ui->tableLexical->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        ui->tableLexical->setItem(i, 1, new QTableWidgetItem(QString::number(tokens[i].type)));
        ui->tableLexical->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(tokens[i].value)));
    }
    ui->outputTabWidget->setCurrentIndex(0);
}

// 前端提取并美化你的 AST 结构辅助函数
QString MainWindow::generateASTString(ASTNode* node, int depth) {
    if (!node) return "";
    QString indent(depth * 4, ' '); // 每层缩进4个空格
    QString res = indent + "[" + QString::fromStdString(node->type);
    if (!node->value.empty()) res += ":" + QString::fromStdString(node->value);
    if (!node->place.empty()) res += " (place=" + QString::fromStdString(node->place) + ")";
    res += "]\n";
    res += generateASTString(node->left, depth + 1);
    res += generateASTString(node->right, depth + 1);
    return res;
}

// ---------------- 功能二：输出语法树 ----------------
void MainWindow::on_btnParseTree_clicked() {
    runCompilePipeline();
    ASTNode* root = calc->getAST();
    QString treeStr = generateASTString(root, 0);
    ui->treeTextEdit->setPlainText(treeStr);
    ui->outputTabWidget->setCurrentIndex(1);
}

// ---------------- 功能三：状态栈分析过程 ----------------
void MainWindow::on_btnLog_clicked() {
    runCompilePipeline();
    vector<string> trace = calc->getTrace();
    QString logText = "====== SLR(1) 状态栈移进归约过程 ======\n";
    for(const string& step : trace) {
        logText += QString::fromStdString(step) + "\n";
    }
    ui->logTextEdit->setPlainText(logText);
    ui->outputTabWidget->setCurrentIndex(2);
}

// ---------------- 功能四：输出四元式 ----------------
void MainWindow::on_btnQuad_clicked() {
    runCompilePipeline();
    vector<Quadruple> quads = calc->getQuadruples();

    ui->tableQuad->setRowCount(quads.size());
    for(int i = 0; i < (int)quads.size(); ++i) {
        ui->tableQuad->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        ui->tableQuad->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(quads[i].op)));
        ui->tableQuad->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(quads[i].arg1)));
        ui->tableQuad->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(quads[i].arg2)));
        ui->tableQuad->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(quads[i].result)));
    }
    ui->outputTabWidget->setCurrentIndex(3);
}

// ---------------- 功能五：查看符号表 ----------------
void MainWindow::on_btnSymbolTable_clicked() {
    runCompilePipeline();
    unordered_map<string, long double> symTable = calc->getSymTable();

    ui->tableSymbols->setRowCount(0);
    int row = 0;
    for(auto& p : symTable) {
        // 按照你的逻辑，过滤掉内部自动生成的 't' 开头临时变量
        if (p.first.empty() || p.first[0] == 't') continue;

        ui->tableSymbols->insertRow(row);
        ui->tableSymbols->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(p.first)));
        ui->tableSymbols->setItem(row, 1, new QTableWidgetItem(QString::number((double)p.second, 'f', 4)));
        row++;
    }
    ui->outputTabWidget->setCurrentIndex(4);
}

// ---------------- 功能六：查看错误信息与执行结果 ----------------
void MainWindow::on_btnErrors_clicked() {
    runCompilePipeline();
    vector<string> errors = calc->getErrors();

    if(errors.empty()) {
        double result = calc->getResult();
        QString successMsg = QString("词法与语法检查完毕：全量编译流程正常，未发现任何异常。\n\n"
                                     "🎉 表达式执行成功！\n当前表达式计算结果为: %1\n\n"
                                     "【提示】变量已被持久化保存在符号表中，随时可被后续算式调用。").arg(result);
        QMessageBox::information(this, "编译与执行成功", successMsg);
    } else {
        QString totalErrors = "====== 检测到以下编译错误 ======\n";
        for(const string& err : errors) {
            totalErrors += "[Error] " + QString::fromStdString(err) + "\n";
        }
        QMessageBox::critical(this, "运行时错误拦截", totalErrors);
    }
}