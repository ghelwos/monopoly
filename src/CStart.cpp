#include "CStart.hpp"

CStart::CStart(int salary) {
    _salary = salary;
    _sprite[1] = "|<--|";
}

void CStart::give_salary(int) {}