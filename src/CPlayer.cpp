#include "CPlayer.hpp"

CPlayer::CPlayer(const std::string& name, int initial_money) {
    _money = initial_money;
    _name = name;
    _num_companies_owned = 0;
    _num_stations_owned = 0;
    _prison_turns_remaining = 0;
    _get_out_of_jail_cards = 0;
}

bool CPlayer::hasEnoughMoney(int price) {
    return (price <= _money);
}

void CPlayer::pay(int price) {
    _money -= price;
}

void CPlayer::gain(int amount) {
    _money += amount;
}

std::ostream& operator<<(std::ostream& out, const CPlayer& player) {
    out << player._name;
    return out;
}

std::array<int, 2> CPlayer::rollDices() {
    std::array<int, 2> res;
    static std::mt19937 g{std::random_device{}()};
    res[0] = std::uniform_int_distribution<>{MIN_DICE_VAL, MAX_DICE_VAL}(g);
    res[1] = std::uniform_int_distribution<>{MIN_DICE_VAL, MAX_DICE_VAL}(g);
    _last_dice_roll = res;
    return res;
}

int CPlayer::getLastRollTotal() {
    return _last_dice_roll[0] + _last_dice_roll[1];
}

void CPlayer::addCompany() {
    _num_companies_owned++;
}

void CPlayer::removeCompany() {
    _num_companies_owned--;
}

void CPlayer::addStation() {
    _num_stations_owned++;
}

void CPlayer::removeStation() {
    _num_stations_owned--;
}

int CPlayer::returnCompaniesRent(const std::array<int, 2>& rent_values, int dice_total) {
    return(rent_values[_num_companies_owned - 1] * dice_total);
}

int CPlayer::returnStationsRent(const std::array<int, 4>& rent_values) {
    return(rent_values[_num_stations_owned - 1]);
}

void CPlayer::startPrisonTimer() {
    _prison_turns_remaining = PRISON_TURNS;
}

bool CPlayer::isInPrison() {
    return _prison_turns_remaining != 0;
}

void CPlayer::spendTurnInPrison() {
    std::cout << "Vous êtes en prison.\n";
    if (_get_out_of_jail_cards != 0) {
        std::cout << "Vous avez une carte qui vous permet de vous libérer, l'utiliser ? O/N\n";
        char answer;
        do {
            std::cin >> answer;
            if (answer == 'O') {
                _get_out_of_jail_cards--;
                _prison_turns_remaining = 0;
                std::cout << "Enfin libre !\n";
                return;
            }
            else if (answer == 'N') {
                std::cout << "Bon, dommage.\n";
            }
            else {
                std::cout << "Veuillez entrer une réponse valide. O/N\n";
            }
        }
        while (answer != 'O' && answer != 'N');
    }
    else { // Player didn't have a get out of jail card or didn't use it
        std::cout << "Voulez-vous payer " << BAIL << " ? O/N\n";
        char answer;
        do {
            std::cin >> answer;
            if (answer == 'O') {
                std::cout << "Caution payée, vous êtes libre.\n";
                _money -= 50;
                _prison_turns_remaining = 0;
                return;
            }
            if (answer == 'N') {
                std::cout << "Bon, il faudra tenter sa chance aux dés !\n";
            }
            else {
                std::cout << "Veuillez enter une réponse valide. O/N\n";
            }
        }
        while (answer != 'O' && answer != 'N');
        // Player didn't want to pay and will roll the dice.
        rollDices();
        std::cout << _last_dice_roll[0] << " et " << _last_dice_roll[1] << ".\n";
        if (_last_dice_roll[0] == _last_dice_roll[1]) {
            std::cout << "Bien joué ! Vous êtes libre.\n";
            _prison_turns_remaining = 0;
            return;
        }
        else {
            if (_prison_turns_remaining > 1) {
                std::cout << "Pas de chance, une prochaine fois.\n";
                _prison_turns_remaining--;
            }
            else {
                std::cout << "Temps écoulé, il faut payer la caution.\n";
                _prison_turns_remaining = 0;
                _money -= 50;
            }
        }
    }
}

void CPlayer::printMoney() {
    std::cout << *this << " possède " << _money << " euros.\n";
}

bool CPlayer::isBankrupt() {
    return _money < 0;
}

void CPlayer::gainGetOutJailCard() {
    _get_out_of_jail_cards++;
}