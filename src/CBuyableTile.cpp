#include "CBuyableTile.hpp"
#define MORTGAGE_RATE 1.1

CBuyableTile::CBuyableTile(int initial_cost, const std::string& name, int owner_id, int mortgage_value) {
	_name = name;
	_owner_id = -1;
	_initial_cost = initial_cost;
	_mortgage_value = mortgage_value;
	_is_mortgaged = false;
}

void CBuyableTile::printInfos() {
	if (_is_mortgaged) {
		std::cout << *this << " : déjà hypothéqué. Valeur de rachat : " << _mortgage_value * MORTGAGE_RATE << ".\n";
	}
	else {
		std::cout << *this << " : " << _mortgage_value << " euros de valeur à l'hypothèque.\n";
	}
}

void CBuyableTile::downgrade(CPlayer& player) {
	if (_is_mortgaged) {
		std::cout << *this << " :  est maintenant libre de tout propriétaire.\n";
		_owner_id = -1;
	}
	else {
		std::cout << *this << " :  est maintenant hypothéquée.\n";
		mortgage();
		player.gain(_mortgage_value / 2);
	}
}

void CBuyableTile::mortgage() {
	_is_mortgaged = true;
}
int CBuyableTile::unmortgage() {
	_is_mortgaged = false;
	return _mortgage_value * MORTGAGE_RATE;
}

bool CBuyableTile::isMortgaged() {
	return _is_mortgaged;
}

bool CBuyableTile::buyBack(CPlayer& player) {
	if (player.hasEnoughMoney(_mortgage_value * MORTGAGE_RATE)) {
		player.pay(unmortgage());
		return true;
	}
	else {
		return false;
	}
}