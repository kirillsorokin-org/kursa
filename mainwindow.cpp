#include "mainwindow.h"

#include "src/date.h"
#include "src/employee.h"

#include <QDate>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>

#include <cstdlib>
#include <exception>

namespace {

// Правильная форма слова «день» для числа n.
QString daysWord(long long n) {
    const long long m100 = std::llabs(n) % 100;
    const long long m10 = std::llabs(n) % 10;
    if (m100 >= 11 && m100 <= 14) {
        return QStringLiteral("дней");
    }
    if (m10 == 1) {
        return QStringLiteral("день");
    }
    if (m10 >= 2 && m10 <= 4) {
        return QStringLiteral("дня");
    }
    return QStringLiteral("дней");
}

// Добавляет в строку пары «подпись – счётчик»: подпись стоит вплотную к своему
// счётчику, между парами оставлен заметный промежуток, лишнее место уходит вправо.
void addDateRow(QHBoxLayout *layout, QWidget *parent, QSpinBox *day, QSpinBox *month,
                QSpinBox *year) {
    const int spinWidth = 90;
    const int pairGap = 24;
    layout->setSpacing(8);

    auto *dayLabel = new QLabel(QStringLiteral("День"), parent);
    auto *monthLabel = new QLabel(QStringLiteral("Месяц"), parent);
    auto *yearLabel = new QLabel(QStringLiteral("Год"), parent);
    dayLabel->setBuddy(day);
    monthLabel->setBuddy(month);
    yearLabel->setBuddy(year);
    day->setFixedWidth(spinWidth);
    month->setFixedWidth(spinWidth);
    year->setFixedWidth(spinWidth);

    layout->addWidget(dayLabel);
    layout->addWidget(day);
    layout->addSpacing(pairGap);
    layout->addWidget(monthLabel);
    layout->addWidget(month);
    layout->addSpacing(pairGap);
    layout->addWidget(yearLabel);
    layout->addWidget(year);
    layout->addStretch(1);
}

}  // namespace

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setObjectName(QStringLiteral("mainWindow"));
    setWindowTitle(QStringLiteral("Курсовой проект – Вариант 76"));
    resize(820, 720);
    setMinimumSize(740, 640);

    auto *central = new QWidget(this);
    central->setObjectName(QStringLiteral("centralWidget"));
    setCentralWidget(central);

    auto *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(14);

    // Группа «Работник».
    auto *employeeGroup = new QGroupBox(QStringLiteral("Работник"), central);
    employeeGroup->setObjectName(QStringLiteral("employeeGroup"));
    auto *employeeForm = new QFormLayout(employeeGroup);
    nameEdit_ = new QLineEdit(employeeGroup);
    nameEdit_->setObjectName(QStringLiteral("nameEdit"));
    nameEdit_->setPlaceholderText(QStringLiteral("Фамилия Имя Отчество"));
    nameEdit_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    employeeForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    employeeForm->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    employeeForm->addRow(QStringLiteral("ФИО"), nameEdit_);
    mainLayout->addWidget(employeeGroup);

    // Группа «Дата начала отпуска».
    auto *vacationGroup = new QGroupBox(QStringLiteral("Дата начала отпуска"), central);
    vacationGroup->setObjectName(QStringLiteral("vacationGroup"));
    auto *vacationLayout = new QHBoxLayout(vacationGroup);
    vacationDaySpin_ = createSpin(1, 31, 1, QStringLiteral("vacationDaySpin"));
    vacationMonthSpin_ = createSpin(1, 12, 1, QStringLiteral("vacationMonthSpin"));
    vacationYearSpin_ = createSpin(1, 9999, 2026, QStringLiteral("vacationYearSpin"));
    addDateRow(vacationLayout, vacationGroup, vacationDaySpin_, vacationMonthSpin_,
               vacationYearSpin_);
    mainLayout->addWidget(vacationGroup);

    // Группа «Текущая дата».
    auto *todayGroup = new QGroupBox(QStringLiteral("Текущая дата"), central);
    todayGroup->setObjectName(QStringLiteral("todayGroup"));
    auto *todayLayout = new QHBoxLayout(todayGroup);
    todayDaySpin_ = createSpin(1, 31, 1, QStringLiteral("todayDaySpin"));
    todayMonthSpin_ = createSpin(1, 12, 1, QStringLiteral("todayMonthSpin"));
    todayYearSpin_ = createSpin(1, 9999, 2026, QStringLiteral("todayYearSpin"));
    addDateRow(todayLayout, todayGroup, todayDaySpin_, todayMonthSpin_, todayYearSpin_);
    mainLayout->addWidget(todayGroup);
    setTodayFields();

    // Группа «Операции».
    auto *operationsGroup = new QGroupBox(QStringLiteral("Операции"), central);
    operationsGroup->setObjectName(QStringLiteral("operationsGroup"));
    auto *operationsLayout = new QVBoxLayout(operationsGroup);
    auto *firstRow = new QHBoxLayout();
    auto *secondRow = new QHBoxLayout();

    auto *dayOffButton = new QPushButton(QStringLiteral("Выходной ли день?"), operationsGroup);
    dayOffButton->setObjectName(QStringLiteral("dayOffButton"));
    auto *decreaseButton = new QPushButton(QStringLiteral("Уменьшить дату на 2 дня"), operationsGroup);
    decreaseButton->setObjectName(QStringLiteral("decreaseButton"));
    auto *daysButton = new QPushButton(QStringLiteral("Дней до отпуска"), operationsGroup);
    daysButton->setObjectName(QStringLiteral("daysButton"));
    auto *infoButton = new QPushButton(QStringLiteral("Информация об объекте"), operationsGroup);
    infoButton->setObjectName(QStringLiteral("infoButton"));
    auto *clearButton = new QPushButton(QStringLiteral("Очистить"), operationsGroup);
    clearButton->setObjectName(QStringLiteral("clearButton"));

    firstRow->addWidget(dayOffButton);
    firstRow->addWidget(decreaseButton);
    firstRow->addWidget(daysButton);
    secondRow->addWidget(infoButton);
    secondRow->addWidget(clearButton);
    operationsLayout->addLayout(firstRow);
    operationsLayout->addLayout(secondRow);
    mainLayout->addWidget(operationsGroup);

    // Группа «Результат».
    auto *resultGroup = new QGroupBox(QStringLiteral("Результат"), central);
    resultGroup->setObjectName(QStringLiteral("resultGroup"));
    auto *resultLayout = new QVBoxLayout(resultGroup);
    resultEdit_ = new QTextEdit(resultGroup);
    resultEdit_->setObjectName(QStringLiteral("resultEdit"));
    resultEdit_->setReadOnly(true);
    resultLayout->addWidget(resultEdit_);
    mainLayout->addWidget(resultGroup, 1);

    statusLabel_ = new QLabel(QStringLiteral("Готово к работе."), central);
    statusLabel_->setObjectName(QStringLiteral("statusLabel"));
    mainLayout->addWidget(statusLabel_);

    connect(dayOffButton, &QPushButton::clicked, this, &MainWindow::checkDayOff);
    connect(decreaseButton, &QPushButton::clicked, this, &MainWindow::decreaseDate);
    connect(daysButton, &QPushButton::clicked, this, &MainWindow::calculateDaysToVacation);
    connect(infoButton, &QPushButton::clicked, this, &MainWindow::showObjectInfo);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearFields);
}

QSpinBox *MainWindow::createSpin(int minimum, int maximum, int value, const QString &name) {
    auto *spin = new QSpinBox(this);
    spin->setObjectName(name);
    spin->setRange(minimum, maximum);
    spin->setValue(value);
    return spin;
}

void MainWindow::setTodayFields() {
    const QDate today = QDate::currentDate();
    todayDaySpin_->setValue(today.day());
    todayMonthSpin_->setValue(today.month());
    todayYearSpin_->setValue(today.year());
}

Date MainWindow::readVacationDate() const {
    return Date(vacationDaySpin_->value(), vacationMonthSpin_->value(), vacationYearSpin_->value());
}

Date MainWindow::readTodayDate() const {
    return Date(todayDaySpin_->value(), todayMonthSpin_->value(), todayYearSpin_->value());
}

void MainWindow::showResult(const QString &text, const QString &status) {
    resultEdit_->setPlainText(text);
    statusLabel_->setText(status);
}

void MainWindow::reportError(const QString &message) {
    resultEdit_->clear();
    statusLabel_->setText(message);
    QMessageBox::warning(this, QStringLiteral("Ошибка"), message);
}

void MainWindow::checkDayOff() {
    try {
        const Date date = readVacationDate();
        QString text = QString::fromStdString(date.information());
        text += date.isDayOff()
                    ? QStringLiteral("\nДень является выходным (воскресенье).")
                    : QStringLiteral("\nДень не является выходным.");
        showResult(text, QStringLiteral("Проверка выходного дня выполнена."));
    } catch (const std::exception &error) {
        reportError(QString::fromUtf8(error.what()));
    }
}

void MainWindow::decreaseDate() {
    try {
        Date date = readVacationDate();
        const QString before = QString::fromStdString(date.toString());
        date.decreaseByTwoDays();
        const QString text = QStringLiteral("Исходная дата: ") + before +
                             QStringLiteral("\nДата после уменьшения на 2 дня: ") +
                             QString::fromStdString(date.toString()) +
                             QStringLiteral(" (") + QString::fromStdString(date.weekdayName()) +
                             QStringLiteral(")");
        showResult(text, QStringLiteral("Дата уменьшена на 2 дня."));
    } catch (const std::exception &error) {
        reportError(QString::fromUtf8(error.what()));
    }
}

void MainWindow::showObjectInfo() {
    try {
        const Employee employee(nameEdit_->text().toStdString(), vacationDaySpin_->value(),
                                vacationMonthSpin_->value(), vacationYearSpin_->value());
        const Date &base = employee;  // виртуальный вызов через ссылку на родителя
        showResult(QString::fromStdString(base.information()),
                   QStringLiteral("Информация об объекте выведена."));
    } catch (const std::exception &error) {
        reportError(QString::fromUtf8(error.what()));
    }
}

void MainWindow::calculateDaysToVacation() {
    try {
        const Employee employee(nameEdit_->text().toStdString(), vacationDaySpin_->value(),
                                vacationMonthSpin_->value(), vacationYearSpin_->value());
        const Date today = readTodayDate();
        const long long days = employee.daysUntilVacation(today);

        QString text = QString::fromStdString(employee.information()) +
                       QStringLiteral("\nТекущая дата: ") + QString::fromStdString(today.toString()) +
                       QStringLiteral("\n");
        if (days > 0) {
            text += QStringLiteral("До отпуска осталось: ") + QString::number(days) +
                    QStringLiteral(" ") + daysWord(days) + QStringLiteral(".");
        } else if (days == 0) {
            text += QStringLiteral("Отпуск начинается сегодня.");
        } else {
            text += QStringLiteral("Отпуск уже начался ") + QString::number(-days) +
                    QStringLiteral(" ") + daysWord(-days) + QStringLiteral(" назад.");
        }
        showResult(text, QStringLiteral("Количество дней до отпуска вычислено."));
    } catch (const std::exception &error) {
        reportError(QString::fromUtf8(error.what()));
    }
}

void MainWindow::clearFields() {
    nameEdit_->clear();
    vacationDaySpin_->setValue(1);
    vacationMonthSpin_->setValue(1);
    vacationYearSpin_->setValue(2026);
    setTodayFields();
    resultEdit_->clear();
    statusLabel_->setText(QStringLiteral("Готово к работе."));
    nameEdit_->setFocus();
}
