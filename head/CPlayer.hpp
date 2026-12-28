#pragma once
#include <string>
#include <array>
#include <random>
#include <iostream>
#define MIN_DICE_VAL 1
#define MAX_DICE_VAL 6
#define PRISON_TURNS 3
#define BAIL 50

class CPlayer {
private:
    bool _is_eliminated;
    std::string _name;
    int _money;
    int _position;
    std::array<int, 2> _last_dice_roll;
    int _num_stations_owned;
    int _num_companies_owned;
    int _prison_turns_remaining;
    int _get_out_of_jail_cards;
public:
    CPlayer(const std::string& name, int initial_money);
    bool hasEnoughMoney(int price);
    std::array<int, 2> rollDices();
    int getLastRollTotal();
    void pay(int price);
    void gain(int amount);
    void addStation();
    void removeStation();
    void addCompany();
    void removeCompany();
    int returnCompaniesRent(std::array<int, 2> rent_values, int dice_total);
    int returnStationsRent(std::array<int, 4> rent_values);
    void goToPrison();
    void spendTurnInPrison();
    bool isInPrison();
    friend std::ostream& operator<<(std::ostream& out, const CPlayer& player);
    void printMoney(); // DEBUG FUNCTION, PUT IN COMMENT
};