#include "CBuyableTile.hpp"

CBuyableTile::CBuyableTile(int initial_cost, const std::string&, int owner_id,
                           int mortgage_value)
    : _initial_cost(initial_cost),
      _mortgage_value(mortgage_value),
      _is_mortgaged(false) {
    (void)owner_id;
}

void CBuyableTile::buy(int) {}
void CBuyableTile::mortgage() {}
void CBuyableTile::unmortgage() {}
CBuyableTile::~CBuyableTile() = default;