// Проверка классов Date и Employee без графического интерфейса.
#include "../src/date.h"
#include "../src/employee.h"

#include <iostream>
#include <stdexcept>
#include <string>

static int failed = 0;
static int total = 0;

static void check(const std::string &name, bool ok, const std::string &got) {
    ++total;
    if (!ok) ++failed;
    std::cout << (ok ? "OK   " : "FAIL ") << name << " -> " << got << "\n";
}

template <class Ex, class F>
static void expectThrow(const std::string &name, F f) {
    ++total;
    try {
        f();
        ++failed;
        std::cout << "FAIL " << name << " -> исключения нет\n";
    } catch (const Ex &e) {
        std::cout << "OK   " << name << " -> " << e.what() << "\n";
    } catch (...) {
        ++failed;
        std::cout << "FAIL " << name << " -> другое исключение\n";
    }
}

int main() {
    { Date d(6, 12, 2026);  check("06.12.2026 выходной", d.isDayOff(), d.weekdayName()); }
    { Date d(4, 11, 2026);  check("04.11.2026 не выходной", !d.isDayOff(), d.weekdayName()); }
    { Date d(4, 11, 2026);  d.decreaseByTwoDays(); check("04.11.2026 - 2 дня", d.toString() == "02.11.2026", d.toString()); }
    { Date d(1, 11, 2026);  d.decreaseByTwoDays(); check("01.11.2026 - 2 дня", d.toString() == "30.10.2026", d.toString()); }
    { Date d(2, 3, 2024);   d.decreaseByTwoDays(); check("02.03.2024 - 2 дня (високосный)", d.toString() == "29.02.2024", d.toString()); }
    { Date d(2, 3, 2026);   d.decreaseByTwoDays(); check("02.03.2026 - 2 дня", d.toString() == "28.02.2026", d.toString()); }
    { Date d(1, 1, 2026);   d.decreaseByTwoDays(); check("01.01.2026 - 2 дня", d.toString() == "30.12.2025", d.toString()); }
    { Date d(2, 1, 2026);   d.decreaseByTwoDays(); check("02.01.2026 - 2 дня", d.toString() == "31.12.2025", d.toString()); }
    { Date d(3, 1, 2026);   d.decreaseByTwoDays(); check("03.01.2026 - 2 дня", d.toString() == "01.01.2026", d.toString()); }
    { Date d(29, 2, 2024);  check("29.02.2024 существует", d.weekdayName() == "четверг", d.weekdayName()); }
    expectThrow<std::invalid_argument>("31.04.2026 недопустима", [] { Date d(31, 4, 2026); });
    expectThrow<std::invalid_argument>("29.02.2026 недопустима", [] { Date d(29, 2, 2026); });
    expectThrow<std::invalid_argument>("месяц 13", [] { Date d(1, 13, 2026); });
    expectThrow<std::invalid_argument>("день 0", [] { Date d(0, 1, 2026); });
    expectThrow<std::invalid_argument>("год 0", [] { Date d(1, 1, 0); });
    expectThrow<std::out_of_range>("01.01.0001 - 2 дня", [] { Date d(1, 1, 1); d.decreaseByTwoDays(); });

    {
        Employee e("Сорокин Кирилл Дмитриевич", 6, 12, 2026);
        Date today(4, 11, 2026);
        long long n = e.daysUntilVacation(today);
        check("до отпуска 32 дня", n == 32, std::to_string(n));
        const Date &base = e;
        check("information() через ссылку на Date", base.information().find("Сорокин") != std::string::npos,
              base.information());
        Date same(6, 12, 2026);
        check("отпуск сегодня = 0", e.daysUntilVacation(same) == 0, std::to_string(e.daysUntilVacation(same)));
        Date later(10, 12, 2026);
        check("отпуск уже начался = -4", e.daysUntilVacation(later) == -4, std::to_string(e.daysUntilVacation(later)));
        Employee ny("Иванов Иван Иванович", 1, 1, 2027);
        Date t2(31, 12, 2026);
        check("через границу года = 1", ny.daysUntilVacation(t2) == 1, std::to_string(ny.daysUntilVacation(t2)));
        check("Employee::isDayOff (06.12.2026)", e.isDayOff(), e.weekdayName());
        Employee c = e; c.decreaseByTwoDays();
        check("Employee::decreaseByTwoDays", c.toString() == "04.12.2026", c.toString());
    }
    expectThrow<std::invalid_argument>("пустое ФИО", [] { Employee e("   ", 1, 1, 2026); });
    expectThrow<std::invalid_argument>("работник: 30.02", [] { Employee e("Иванов", 30, 2, 2026); });

    std::cout << "\nПроверок: " << total << ", ошибок: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
