#include "employee.h"

#include <stdexcept>

namespace {

bool isBlank(const std::string &text) {
    return text.find_first_not_of(" \t\r\n") == std::string::npos;
}

}  // namespace

Employee::Employee(const std::string &fullName, int vacationDay, int vacationMonth,
                   int vacationYear)
    : Date(vacationDay, vacationMonth, vacationYear), fullName_(fullName) {
    if (isBlank(fullName_)) {
        throw std::invalid_argument("ФИО работника не должно быть пустым.");
    }
}

std::string Employee::information() const {
    return "Работник: " + fullName_ + ".\nДата начала отпуска: " + toString() +
           ", день недели: " + weekdayName() + ".";
}

long long Employee::daysUntilVacation(const Date &today) const {
    return dayNumber() - today.dayNumber();
}
