#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <math.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowIcon(QIcon("E:/Qt/work/lab1/tubiao.ico"));

    // 初始化变量
    newInput = true;
    hasResult = false;
    lastOperation = "";

    // 数字按钮连接
    connect(ui->btnNum0,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum1,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum2,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum3,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum4,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum5,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum6,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum7,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum8,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum9,SIGNAL(clicked()),this,SLOT(btnNumClicked()));

    // 二元运算符连接
    connect(ui->btnPlus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMinus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMultiple,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnDivide,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));

    // 一元运算符连接
    connect(ui->btnPercentage,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnInverse,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSquare,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSqrt,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSign, SIGNAL(clicked()), this, SLOT(btnUnaryOperatorClicked()));

    // 初始化显示
    updateDisplay();
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::calculation(bool *ok)
{
    double result = 0;
    bool calculationOk = false;

    if(operands.size() >= 2 && opcodes.size() > 0)
    {
        double operand1 = operands.at(0).toDouble();
        double operand2 = operands.at(1).toDouble();
        QString op = opcodes.at(0);

        if(op == "+")
            result = operand1 + operand2;
        else if(op == "-")
            result = operand1 - operand2;
        else if(op == "×")
            result = operand1 * operand2;
        else if(op == "÷") {
            if(operand2 != 0) {
                result = operand1 / operand2;
                calculationOk = true;
            } else {
                // 除零错误
                if(ok) *ok = false;
                return "Error";
            }
        }

        calculationOk = true;

        // 保存操作记录用于显示
        lastOperation = operands.at(0) + " " + op + " " + operands.at(1) + " =";

        // 清除已计算的操作数和运算符
        operands.clear();
        opcodes.clear();

        // 将结果作为新的操作数
        operands.push_back(QString::number(result));

        // 设置结果标志
        hasResult = true;

        ui->statusbar->showMessage(QString("Calculation complete: result = %1").arg(result));
    }
    else {
        ui->statusbar->showMessage(QString("operands: %1, opcodes: %2").arg(operands.size()).arg(opcodes.size()));
    }

    if(ok) *ok = calculationOk;
    return QString::number(result);
}

void MainWindow::updateDisplay()
{
    QString upperDisplay = "";
    QString lowerDisplay = operand;

    // 构建上行显示内容
    if(!lastOperation.isEmpty()) {
        upperDisplay = lastOperation;
    } else if(operands.size() > 0 && opcodes.size() > 0) {
        // 显示第一个操作数和运算符（等待第二个操作数）
        upperDisplay = operands.at(0) + " " + opcodes.at(0);
    }

    // 如果当前有操作数输入，显示在下行
    if(operand.isEmpty() && operands.size() > 0) {
        lowerDisplay = operands.last();
    }

    // 如果上下行都为空，显示0
    if(lowerDisplay.isEmpty()) {
        lowerDisplay = "0";
    }

    ui->displayUpper->setText(upperDisplay);
    ui->displayLower->setText(lowerDisplay);
}

void MainWindow::updateUnaryDisplay(const QString& operation, const QString& value, const QString& result)
{
    QString upperDisplay = "";

    if (operation == "%") {
        upperDisplay = value + " % =";
    } else if (operation == "1/x") {
        upperDisplay = "1/(" + value + ") =";
    } else if (operation == "x²") {
        upperDisplay = "sqr(" + value + ") =";
    } else if (operation == "√") {
        upperDisplay = "√(" + value + ") =";
    } else if (operation == "±") {
        upperDisplay = "negate(" + value + ") =";
    }

    ui->displayUpper->setText(upperDisplay);
    ui->displayLower->setText(result);
}

void MainWindow::btnNumClicked()
{
    QString digit = qobject_cast<QPushButton *>(sender())->text();

    //如果有计算结果且按数字键，开始新运算
    if (hasResult && newInput) {
        // 清除之前的结果，开始新运算
        operands.clear();
        opcodes.clear();
        lastOperation.clear();
        hasResult = false;
        operand = "";
    }

    if(newInput) {
        operand = "";
        newInput = false;
    }

    if(digit == "0" && operand == "0")
        digit = "";

    if(operand == "0" && digit != "0")
        operand = "";

    operand += digit;
    updateDisplay();
}

void MainWindow::on_btnPeriod_clicked()
{
    //如果有计算结果且按小数点，开始新运算
    if (hasResult && newInput) {
        operands.clear();
        opcodes.clear();
        lastOperation.clear();
        hasResult = false;
        operand = "0";
        newInput = false;
    }

    if(newInput) {
        operand = "0";
        newInput = false;
    }

    if(!operand.contains(".")) {
        if(operand.isEmpty()) {
            operand = "0";
        }
        operand += ".";
    }
    updateDisplay();
}

void MainWindow::on_btnDel_clicked()
{
    if(!newInput) {
        operand = operand.left(operand.length() - 1);
        if(operand.isEmpty()) {
            newInput = true;
        }
        updateDisplay();
    }
}

void MainWindow::btnBinaryOperatorClicked()
{
    QString opcode = qobject_cast<QPushButton *>(sender())->text();
    qDebug() << "Operator clicked:" << opcode;

    // 如果有计算结果，进行连续运算
    if (hasResult) {
        //确保使用最新的结果显示
        QString currentResult;
        if (!operand.isEmpty()) {
            // 如果operand有值，使用operand（这是一元运算的结果）
            currentResult = operand;
            // 将一元运算结果保存到operands中
            operands.clear();
            operands.push_back(currentResult);
            operand = ""; // 清空operand
        } else if (!operands.isEmpty()) {
            // 使用operands中的最新结果
            currentResult = operands.last();
        } else if (ui->displayLower->text() != "" && ui->displayLower->text() != "0") {
            // 使用显示区域的值
            currentResult = ui->displayLower->text();
            operands.clear();
            operands.push_back(currentResult);
        } else {
            return; // 没有可用的值
        }

        // 更新上行显示：显示最新的结果和新的运算符
        lastOperation = currentResult + " " + opcode;

        // 保留当前结果作为第一个操作数，只添加运算符
        opcodes.clear();
        opcodes.push_back(opcode);
        hasResult = false;  // 重置结果标志，等待第二个操作数
        newInput = true;
        updateDisplay();
        ui->statusbar->showMessage("Continuous operation with: " + opcode);
        return;
    }

    if(!operand.isEmpty()) {
        operands.push_back(operand);
        operand = "";
    }

    // 如果已经有操作数和运算符，先计算
    if(operands.size() >= 2 && opcodes.size() > 0) {
        QString result = calculation();
        operands.clear();
        operands.push_back(result);
    }

    opcodes.clear();
    opcodes.push_back(opcode);

    newInput = true;
    updateDisplay();

    ui->statusbar->showMessage("Operator: " + opcode);
}

void MainWindow::btnUnaryOperatorClicked()
{
    QString currentValue;
    QString originalValue; // 保存原始值用于显示

    // 优先使用operand，然后使用operands，最后使用显示区域
    if(!operand.isEmpty()) {
        currentValue = operand;
        originalValue = operand;
    } else if(!operands.isEmpty()) {
        currentValue = operands.last();
        originalValue = currentValue;
        // 将operands中的值转移到operand中进行一元运算
        operand = currentValue;
        operands.clear(); // 清空operands，因为一元运算会生成新结果
    } else if(ui->displayLower->text() != "" && ui->displayLower->text() != "0") {
        currentValue = ui->displayLower->text();
        originalValue = currentValue;
        operand = currentValue; // 设置到operand中
    } else {
        return;
    }

    double result = currentValue.toDouble();
    QString op = qobject_cast<QPushButton*>(sender())->text();

    if(op == "%")
        result /= 100.0;
    else if (op == "1/x")
        result = 1 / result;
    else if(op == "x²")
        result *= result;
    else if(op == "√")
        result = sqrt(result);
    else if(op == "±")
        result = -result;

    //一元运算的结果保存在operand中，并更新operands
    operand = QString::number(result);
    operands.clear(); // 清空之前的操作数
    operands.push_back(operand); // 将一元运算结果作为新的操作数

    newInput = true;
    hasResult = true;

    // 使用专门的函数更新一元运算显示
    updateUnaryDisplay(op, originalValue, operand);

    ui->statusbar->showMessage("Unary operation: " + op);
}

void MainWindow::on_btnEqual_clicked()
{
    if(!operand.isEmpty()) {
        operands.push_back(operand);
        operand = "";
    }

    if(operands.size() >= 2 && opcodes.size() > 0) {
        QString result = calculation();
        newInput = true;
        updateDisplay();
    } else if(operands.size() == 1 && opcodes.size() == 0) {
        // 只有一个操作数，显示它
        hasResult = true;
        updateDisplay();
    }
}

void MainWindow::on_btnClearall_clicked()
{
    operand.clear();
    operands.clear();
    opcodes.clear();
    lastOperation.clear();
    newInput = true;
    hasResult = false;
    updateDisplay();
    ui->statusbar->showMessage("Cleared all");
}

void MainWindow::on_btnClear_clicked()
{
    operand.clear();
    newInput = true;
    //CE不清除operands和opcodes，只清除当前输入
    updateDisplay();
    ui->statusbar->showMessage("Cleared current entry");
}


void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_0)
        ui->btnNum0->animateClick();
    else if(event->key() == Qt::Key_1)
        ui->btnNum1->animateClick();
    else if(event->key() == Qt::Key_2)
        ui->btnNum2->animateClick();
    else if(event->key() == Qt::Key_3)
        ui->btnNum3->animateClick();
    else if(event->key() == Qt::Key_4)
        ui->btnNum4->animateClick();
    else if(event->key() == Qt::Key_5)
        ui->btnNum5->animateClick();
    else if(event->key() == Qt::Key_6)
        ui->btnNum6->animateClick();
    else if(event->key() == Qt::Key_7)
        ui->btnNum7->animateClick();
    else if(event->key() == Qt::Key_8)
        ui->btnNum8->animateClick();
    else if(event->key() == Qt::Key_9)
        ui->btnNum9->animateClick();

    else if(event->key() == Qt::Key_Plus)
        ui->btnPlus->animateClick();
    else if(event->key() == Qt::Key_Minus)
        ui->btnMinus->animateClick();
    else if(event->key() == Qt::Key_Asterisk)
        ui->btnMultiple->animateClick();
    else if(event->key() == Qt::Key_Slash)
        ui->btnDivide->animateClick();
    else if(event->key() == Qt::Key_Period || event->key() == Qt::Key_Comma)
        ui->btnPeriod->animateClick();
    else if(event->key() == Qt::Key_Percent)
        ui->btnPercentage->animateClick();

    // CE功能
    else if(event->key() == Qt::Key_Delete)
        ui->btnClear->animateClick();

    // 功能键
    else if(event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
        ui->btnEqual->animateClick();
    else if(event->key() == Qt::Key_Escape)
        ui->btnClearall->animateClick();
    else if(event->key() == Qt::Key_Backspace)
        ui->btnDel->animateClick();
}
