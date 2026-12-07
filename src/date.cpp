#include "date.h"

#include <stdexcept>

namespace {

const int kMinYear = 1;
const int kMaxYear = 9999;

std::string twoDigits(int value) {
    return (value < 10 ? "0" : "") + std::to_string(value);
}

std::string fourDigits(int value) {
    std::string text = std::to_string(value);
    while (text.size() < 4) {
        text = "0" + text;
    }
    return text;
}

}  // namespace

Date::Date(int day, int month, int year)
    : day_(day), month_(month), year_(year) {
    if (year < kMinYear || year > kMaxYear) {
        throw std::invalid_argument("Год должен быть в диапазоне от 1 до 9999.");
    }
    if (month < 1 || month > 12) {
        throw std::invalid_argument("Месяц должен быть в диапазоне от 1 до 12.");
    }
    const int limit = daysInMonth(month, year);
    if (day < 1 || day > limit) {
        throw std::invalid_argument(
            "Для месяца " + std::to_string(month) + " года " + std::to_string(year) +
            " день должен быть в диапазоне от 1 до " + std::to_string(limit) + ".");
    }
}

bool Date::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int Date::daysInMonth(int month, int year) {
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

std::string Date::toString() const {
    return twoDigits(day_) + "." + twoDigits(month_) + "." + fourDigits(year_);
}

long long Date::dayNumber() const {
    // Число дней от 01.01.1970 по григорианскому календарю.
    long long y = year_;
    const long long m = month_;
    const long long d = day_;
    y -= (m <= 2) ? 1 : 0;
    const long long era = (y >= 0 ? y : y - 399) / 400;
    const long long yoe = y - era * 400;
    const long long doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
    const long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int Date::dayOfWeek() const {
    // 01.01.1970 - четверг.
    long long w = (dayNumber() + 4) % 7;
    if (w < 0) {
        w += 7;
    }
    return static_cast<int>(w);
}

std::string Date::weekdayName() const {
    static const char *names[7] = {"воскресенье", "понедельник", "вторник", "среда",
                                   "четверг", "пятница", "суббота"};
    return names[dayOfWeek()];
}

std::string Date::information() const {
    return "Дата: " + toString() + ", день недели: " + weekdayName() + ".";
}

bool Date::isDayOff() const {
    return dayOfWeek() == 0;
}

void Date::decreaseByTwoDays() {
    int day = day_ - 2;
    int month = month_;
    int year = year_;
    if (day < 1) {
        month -= 1;
        if (month < 1) {
            month = 12;
            year -= 1;
        }
        if (year < kMinYear) {
            throw std::out_of_range("Дата выходит за допустимый диапазон: год меньше 1.");
        }
        day += daysInMonth(month, year);
    }
    day_ = day;
    month_ = month;
    year_ = year;
}
