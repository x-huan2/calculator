#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QStack>
#include <QKeyEvent>
// #include <QMap>
// #include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QString operand;
    QString opcode;
    QStringList operands;
    QStringList opcodes;
    QString lastOperation;
    bool newInput;
    bool hasResult;
    // QMap<int,QPushButton*> digitNTNs;

    QString calculation(bool *oK=NULL);
    void updateDisplay();
    void updateUnaryDisplay(const QString& operation, const QString& value, const QString& result);

private slots:
    void btnNumClicked();
    void btnBinaryOperatorClicked();
    void btnUnaryOperatorClicked();
    // void on_btnPlusMinus_clicked();

    void on_btnPeriod_clicked();
    void on_btnDel_clicked();
    void on_btnClear_clicked();
    void on_btnClearall_clicked();
    void on_btnEqual_clicked();

    virtual void keyPressEvent(QKeyEvent *event);

private:
    Ui::MainWindow *ui;
    QLabel *statusMsgLabel;
};
#endif // MAINWINDOW_H
