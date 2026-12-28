#include "CBuyableTile.hpp"

CBuyableTile::CBuyableTile(int initial_cost, const std::string& name, int owner_id, int mortgage_value) {
	_name = name;
	_owner_id = -1;
	_initial_cost = initial_cost;
	_mortgage_value = mortgage_value;
	_is_mortgaged = false;
}

void CBuyableTile::buy(int) {}
void CBuyableTile::mortgage() {}
void CBuyableTile::unmortgage() {}