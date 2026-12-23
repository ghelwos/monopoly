#include "CTax.hpp"

CTax::CTax(int tax_amount) {
    _tax_amount = tax_amount;
    _sprite[0]= "-----";
    _sprite[1]= "|TAX|";
    _sprite[2]= "|   |";
    _sprite[3]= "|   |";
    _sprite[4]= "-----";
}

CTax::~CTax() = default;