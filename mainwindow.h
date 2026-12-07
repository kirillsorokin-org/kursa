#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLabel;
class QLineEdit;
class QSpinBox;
class QTextEdit;
class Date;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QSpinBox *createSpin(int minimum, int maximum, int value, const QString &name);

    Date readVacationDate() const;
    Date readTodayDate() const;
    void showResult(const QString &text, const QString &status);
    void reportError(const QString &message);
    void setTodayFields();

    void checkDayOff();
    void decreaseDate();
    void showObjectInfo();
    void calculateDaysToVacation();
    void clearFields();

    QLineEdit *nameEdit_;
    QSpinBox *vacationDaySpin_;
    QSpinBox *vacationMonthSpin_;
    QSpinBox *vacationYearSpin_;
    QSpinBox *todayDaySpin_;
    QSpinBox *todayMonthSpin_;
    QSpinBox *todayYearSpin_;
    QTextEdit *resultEdit_;
    QLabel *statusLabel_;
};

#endif // MAINWINDOW_H
