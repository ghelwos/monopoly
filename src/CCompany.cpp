#include "CCompany.hpp"

CCompany::CCompany(const std::string& name, int initial_cost, std::array<int, 2> rent_values, int mortgage_value) : CBuyableTile(initial_cost, name, -1, mortgage_value), _rent_values(rent_values) {
    _sprite[1] = "|CMP|";
}

bool CCompany::play(std::vector<CPlayer>& players, int player_id) {
    std::cout << "Vous êtes sur : " << *this << ".\n";
    if (_owner_id == -1) { // This tile is not owned by anybody
        std::cout << "Cette case n'appartient à personne.\n";
        std::cout << "Le prix d'achat est de :" << _initial_cost << " euros.\n";
        if (players[player_id].hasEnoughMoney(_initial_cost)) {
            std::cout << "Vous avez suffisament d'argent, voulez-vous l'acheter ? O/N\n";
            char answer;
            do {
                std::cin >> answer;
                if (answer == 'O') {
                    players[player_id].pay(_initial_cost);
                    players[player_id].addCompany();
                    _owner_id = player_id;
                    std::cout << "Propriété acquise !\n";
                    return false;
                }
                else if (answer == 'N') { // Player doesn't want to buy tile, need to start auction
                    return true;
                }
                else {
                    std::cout << "Veuillez entrer une réponse valide. O/N\n";
                }
            }
            while (answer != 'O' && answer != 'N');
        }
        else { // Player doesn't have enough money, need to start auction
            std::cout << "Vous n'avez pas d'argent pour acheter cette propriété.\n";
            return true;
        }
    }
    else if (_owner_id == player_id) { // Tile belongs to this player
        std::cout << "Cette case vous appartient.\n";
        return false;
    }
    else { // Tile belongs to another player
        std::cout << "Cette case est la propriété de : " << players[_owner_id] << ".\n";
        players[player_id].pay(players[_owner_id].returnCompaniesRent(_rent_values, players[player_id].getLastRollTotal()));
        players[_owner_id].gain(players[_owner_id].returnCompaniesRent(_rent_values, players[player_id].getLastRollTotal()));
        return false;
    }
}

void CCompany::downgrade(CPlayer& player) {
    if (_is_mortgaged) {
        std::cout << *this << " :  est maintenant libre de tout propriétaire.\n";
        _owner_id = -1;
        player.removeCompany();
    }
    else {
        std::cout << *this << " : est maintenant hypothéquée.\n";
        mortgage();
        player.gain(_mortgage_value);
    }
}