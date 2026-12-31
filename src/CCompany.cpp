#include "CCompany.hpp"

CCompany::CCompany(const std::string& name, int initial_cost, const std::array<int, 2>& rent_values, int mortgage_value) : CBuyableTile(initial_cost, name, mortgage_value), _rent_values(rent_values) {
    _sprite[1] = "|CMP|";
}

EPlayResult CCompany::play(std::vector<CPlayer>& players, int player_id) {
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
                    return nothing;
                }
                else if (answer == 'N') { // Player doesn't want to buy tile, need to start auction
                    return launch_auction;
                }
                else {
                    std::cout << "Veuillez entrer une réponse valide. O/N\n";
                }
            }
            while (answer != 'O' && answer != 'N');
        }
        else { // Player doesn't have enough money, need to start auction
            std::cout << "Vous n'avez pas d'argent pour acheter cette propriété.\n";
            return launch_auction;
        }
    }
    else if (_owner_id == player_id) { // Tile belongs to this player
        std::cout << "Cette case vous appartient.\n";
        return nothing;
    }
    else { // Tile belongs to another player
        std::cout << "Cette case est la propriété de : " << players[_owner_id] << ".\n";
        players[player_id].pay(players[_owner_id].returnCompaniesRent(_rent_values, players[player_id].getLastRollTotal()));
        players[_owner_id].gain(players[_owner_id].returnCompaniesRent(_rent_values, players[player_id].getLastRollTotal()));
        return nothing;
    }
    return nothing;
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

void CCompany::auction(std::vector<CPlayer>& players) {
    std::cout << "Enchères pour : " << *this << ".\n";
	std::cout << "Prix d'entrée : " << _initial_cost << " euros.\n";
	int current_price = _initial_cost;
	int current_buyer = -1;
	int answer;
	std::cout << "Est-ce qu'un joueur veut (sur)enchérir ? Entrez l'identifiant, -1 si personne.\n";
    do {
        std::cout << "Prix actuel de l'enchère : " << current_price << " euros.\n";
        std::cin >> answer;
        if (answer >= 0 && answer < static_cast<int>(players.size())) {
            answer--;
            std::cout << players[answer] << ", combien est-ce que vous enchérissez ?\n";
            int offer;
            std::cin >> offer;
            if (offer > current_price) {
                if (players[answer].hasEnoughMoney(offer)) {
                    std::cout << "Nouvelle offre prise en compte !\n";
                    current_price = offer;
                    current_buyer = answer;
                }
                else {
                    std::cout << "Vous n'avez pas les fonds nécessaires pour cette offre...\n";
                }
            }
            else {
                std::cout << "L'offre doit-être supérieure à l'enchère en cours...\n";
            }
        }
        else if (answer == -1) {
            std::cout << "Fin de la vente aux enchères.\n";
        }
        else {
            std::cout << "Veuillez entrer une réponse valide.\n";
        }
    } 
    while (answer != -1);

    if (current_buyer != -1) {
        std::cout << players[current_buyer] << " remporte l'enchère !\n";
        _owner_id = current_buyer;
        players[current_buyer].pay(current_price);
        players[current_buyer].addCompany();
    }
    else {
        std::cout << "Il semble que personne n'en veuille...\n";
    }
}