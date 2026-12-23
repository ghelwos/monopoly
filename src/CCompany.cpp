#include "CCompany.hpp"

CCompany::CCompany(const std::string& name, int initial_cost, std::array<int, 2> rent_values, int mortgage_value) : CBuyableTile(initial_cost, name, -1, mortgage_value), _rent_values(rent_values) {
    _num_companies_owned = std::make_shared<int>(0);
    _sprite[0] = "-----";
    _sprite[1] = "|CMP|";
    _sprite[2] = "|   |";
    _sprite[3] = "|   |";
    _sprite[4] = "-----";
}