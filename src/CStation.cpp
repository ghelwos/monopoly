#include "CStation.hpp"

CStation::CStation(const std::string& name, int initial_cost, std::array<int, 4> rent_values, int mortgage_value): CBuyableTile(initial_cost, name, -1, mortgage_value) {
      _rent_values = rent_values;
      _stations_owned = std::make_shared<int>(0);
      _sprite[0]= "-----";
      _sprite[1]= "|STA|";
      _sprite[2]= "|   |";
      _sprite[3]= "|   |";
      _sprite[4]= "-----";
}
