#include "CAvenue.hpp"

CAvenue::CAvenue(const std::string& name, int initial_cost, const std::array<int, 6>& rent_values, int mortgage_value, int house_cost, const std::string& color_group): CBuyableTile(initial_cost, name, mortgage_value) {
      _name = name;
      _house_cost = house_cost;
      _house_count = 0;
      _rent_values = rent_values;
      _colour = color_group;
}

EPlayResult CAvenue::play(std::vector<CPlayer>& players, int player_id) {
      std::cout << "Vous êtes sur : " << *this << ".\n";
      if (_owner_id == -1) { // Tile is not owned by anybody
            std::cout << "Le prix d'achat est de : " << _initial_cost << " euros.\n";
            std::cout << "Cette case n'appartient à personne.\n";
            if (players[player_id].hasEnoughMoney(_initial_cost)) {
                  std::cout << "Vous avez suffisament d'argent, voulez-vous l'acheter ? O/N\n";
                  char answer;
                  do {
                        std::cin >> answer;
                        if (answer == 'O') {
                              players[player_id].pay(_initial_cost);
                              _owner_id = player_id;
                              std::cout << "Propriété acquise !\n";
                              return nothing;
                        }
                        else if (answer == 'N') { // Player doesn't want to buy tile, need to start auction.
                              return launch_auction;
                        }
                        else {
                              std::cout << "Veuillez entrer une réponse valide. O/N\n";
                        }
                  }
                  while (answer != 'O' && answer != 'N');
            }
            else { // Player doesn't have enough money, need to start auction
                  std::cout << "Vous n'avez pas assez d'argent pour acheter cette propriété.\n";
                  return launch_auction;
            }
      }
      else if (_owner_id == player_id) { // Tile belongs to this player
            std::cout << "Cette case vous appartient.\n";
            if (_is_monopoly) { // Tile is part of a monopoly.
                  if (_house_count == 5) {
                        std::cout << "Vous possédez déjà un hôtel ici, impossible de construire davantage.\n";
                  }
                  else {
                        std::cout << "Voulez-vous construire une maison ? O/N\n";
                        char answer;
                        do {
                              std::cin >> answer;
                              if (answer == 'O') {
                                    if(players[player_id].hasEnoughMoney(_house_cost)) {
                                          _house_count++;
                                          players[player_id].pay(_house_cost);
                                          updateSprite();
                                    }
                                    else {
                                          std::cout << "Vous n'avez pas suffisament d'argent pour bâtir de nouvelle maison.\n";
                                    }
                              }
                              else if (answer == 'N') { // 
                                    std::cout << "Pas de maison ajoutée.\n";
                              }
                              else {
                                    std::cout << "Veuillez entrer une réponse valide. O/N\n";
                              }
                        }
                        while (answer != 'O' && answer != 'N');
                  }
            }
            else {
                  std::cout << "Vous n'avez pas le monopole, vous ne pouvez pas construire sur cette case.\n";
            }
            return nothing;
      }
      else { // Tile belongs to another player
            std::cout << "Cette case est la propriété de : " << players[_owner_id] << ".\n";
            if (_is_monopoly) {
                  players[player_id].pay(_rent_values[_house_count] * 2);
                  players[_owner_id].gain(_rent_values[_house_count] * 2);
            }
            else {
                  players[player_id].pay(_rent_values[_house_count]);
                  players[_owner_id].gain(_rent_values[_house_count]);
            return nothing;
      }
      }
      return nothing;
} 

void CAvenue::updateSprite() {
      switch(_house_count) {
            case 0: {
                  _sprite[1] = {'|', ' ', ' ', ' ', '|'};
            }
            case 1: {
                  _sprite[1] = {'|', '1', 'M', ' ', '|'};
            }
            case 2: {
                  _sprite[1] = {'|', '2', 'M', ' ', '|'};
            }
            case 3: {
                  _sprite[1] = {'|', '3', 'M', ' ', '|'};
            }
            case 4: {
                  _sprite[1] = {'|', '4', 'M', ' ', '|'};
            }
            case 5: {
                  _sprite[1] = {'|', ' ', 'H', ' ', '|'};
            }
            default: {
                  _sprite[1] = {'|', ' ', ' ', ' ', '|'};
            }
      }
}

void CAvenue::downgrade(CPlayer& player) {
      if (_house_count > 0) {
            std::cout << *this << " : maison détruite.\n";
            _house_count--;
            player.gain(_house_cost / 2);
      }
      else {
            if (_is_mortgaged) {
                  std::cout << *this << " :  est maintenant libre de tout propriétaire.\n";
	            _owner_id = -1;
            }
            else {
                  std::cout << *this << " : est maintenant hypothéquée.\n";
                  mortgage();
                  player.gain(_mortgage_value);
            }
      }
}


void CAvenue::auction(std::vector<CPlayer>& players) {
      std::cout << "Enchères pour : " << *this << ".\n";
	std::cout << "Prix d'entrée : " << _initial_cost << " euros.\n";
	int current_price = _initial_cost;
	int current_buyer = -1;
	int answer;
	std::cout << "Est-ce qu'un joueur veut (sur)enchérir ? Entrez l'identifiant, -1 si personne.\n";
	do {
            std::cout << "Prix actuel de l'enchère : " << current_price << " euros.\n";
            for (int i = 0 ; i < static_cast<int>(players.size()) ; i++) {
                  std::cout << i + 1 << " :  " << players[i] << ".\n"; 
            }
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
            else if (answer == -1){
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
      }
      else {
            std::cout << "Il semble que personne n'en veuille...\n";
      }
}

int CAvenue::maintenanceCost(int house_fee, int hotel_fee){
      if (_house_count == 5) {
            return hotel_fee;
      }
      else {
            return _house_count * house_fee;
      }
}