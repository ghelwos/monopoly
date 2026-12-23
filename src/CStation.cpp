#include "CStation.hpp"

CStation::CStation(const std::string&, int, std::array<int, 4> rent_values,
                   int mortgage_value)
    : _rent_values(rent_values),
      _mortgage_value(mortgage_value),
      _stations_owned(std::make_shared<int>(0)) {}

CStation::~CStation() = default;
