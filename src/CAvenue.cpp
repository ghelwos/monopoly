#include "CAvenue.hpp"

CAvenue::CAvenue(const std::string& name, int initial_cost, std::array<int, 6> rent_values, int mortgage_value, int house_cost, const std::string& color_group): CBuyableTile(initial_cost, name, -1, mortgage_value) {
      _house_cost = house_cost;
      _house_count = 0;
      _rent_values = rent_values;
      _color_group = color_group;
      _sprite[0]= "-----";
      _sprite[1]= "|   |";
      _sprite[2]= "|   |";
      _sprite[3]= "|   |";
      _sprite[4]= "-----";
}