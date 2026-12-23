#include "CPrison.hpp"

CPrison::CPrison(int prison_fee) {
    _prison_fee = prison_fee;
    _remaining_turns_in_prison = std::vector<int>(6, -1);
    _sprite[1] = "| P |";
}
