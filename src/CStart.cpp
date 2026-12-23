#include "CStart.hpp"

CStart::CStart(int salary) {
    _salary = salary;
    _sprite[0] = "-----";
    _sprite[1] = "|<--|";
    _sprite[2] = "|   |";
    _sprite[3] = "|   |";
    _sprite[4] = "-----";
}

void CStart::give_salary(int) {}