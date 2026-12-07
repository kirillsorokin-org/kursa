#ifndef DATE_H
#define DATE_H

#include <string>

// Родительский класс: дата из трёх чисел (день, месяц, год).
class Date {
public:
    Date(int day, int month, int year);
    virtual ~Date() = default;

    // Строка с информацией об объекте.
    virtual std::string information() const;

    // Метод обработки 1: является ли день выходным (воскресенье).
    bool isDayOff() const;

    // Метод обработки 2: уменьшение даты на два дня.
    void decreaseByTwoDays();

    int day() const { return day_; }
    int month() const { return month_; }
    int year() const { return year_; }

    std::string toString() const;       // дд.мм.гггг
    std::string weekdayName() const;    // название дня недели
    long long dayNumber() const;        // число дней от 01.01.1970

    static bool isLeapYear(int year);
    static int daysInMonth(int month, int year);

protected:
    int dayOfWeek() const;              // 0 - воскресенье, ..., 6 - суббота

    int day_;
    int month_;
    int year_;
};

#endif // DATE_H
