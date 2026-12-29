#include "CBuyableTile.hpp"

CBuyableTile::CBuyableTile(int initial_cost, const std::string& name, int owner_id, int mortgage_value) {
	_name = name;
	_owner_id = -1;
	_initial_cost = initial_cost;
	_mortgage_value = mortgage_value;
	_is_mortgaged = false;
}

void CBuyableTile::printInfos() {
	std::cout << *this << " : " << _mortgage_value << " euros de valeur à l'hypothèque.\n";
}

void CBuyableTile::downgrade(CPlayer& player) {
	std::cout << *this << " :  est maintenant libre de tout propriétaire.\n";
	_owner_id = -1;
	player.gain(_initial_cost / 2);
}

void CBuyableTile::mortgage() {}
void CBuyableTile::unmortgage() {}