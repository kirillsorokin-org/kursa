#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "date.h"

#include <string>

// Дочерний класс: работник. Унаследованная дата - дата начала отпуска,
// дополнительное поле - ФИО.
class Employee : public Date {
public:
    Employee(const std::string &fullName, int vacationDay, int vacationMonth, int vacationYear);

    std::string information() const override;

    // Количество дней от даты today до начала отпуска.
    long long daysUntilVacation(const Date &today) const;

    const std::string &fullName() const { return fullName_; }

private:
    std::string fullName_;
};

#endif // EMPLOYEE_H
