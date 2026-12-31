#include "CGameManager.hpp"
#include <iostream>
#include <map>
#include <stdexcept>
#define TILE_SPRITE_SIZE 5

CGameManager::CGameManager(const std::vector<CPlayer>& players, const std::vector<std::shared_ptr<CTile>>& board, int prison_position) {  
    _players = players;
    _board = board;
    _board_size = static_cast<int>(_board.size());
    _nb_players = static_cast<int>(_players.size());
    _remainingPlayers.assign(_nb_players, remaining);
    _prison_position = prison_position;
    _player_positions.assign(_nb_players, 0);
}

void CGameManager::printBoard() {
    // First line
    int n = _board_size;
    int top_left = n / 2;
    int bottom_left = n / 4;
    int top_right = 3 * n / 4 + 1;

    for (int i = 0; i < TILE_SPRITE_SIZE; i++) {
        for (int j = top_left; j < top_right; j++) {

            std::array<int, 3> rgb_triplet = _board[j]->return_rgb();
            std::cout << "\033[38;2;" << rgb_triplet[0] << ";" << rgb_triplet[1] << ";" << rgb_triplet[2] << "m";
            std::cout << _board[j]->return_line_from_sprite(i);
            std::cout << "\033[0m";
        }
        std::cout << std::endl;
    }

    // Second to second to last lines

    int left_value = top_left - 1;
    int right_value = top_right;

    int space_number = (n / 4 - 1) * TILE_SPRITE_SIZE;

    while (left_value > bottom_left) {
        for (int i = 0; i < TILE_SPRITE_SIZE; i++) {

            std::array<int, 3> rgb_triplet = _board[left_value]->return_rgb();
            std::cout << "\033[38;2;" << rgb_triplet[0] << ";" << rgb_triplet[1] << ";" << rgb_triplet[2] << "m";
            std::cout << _board[left_value]->return_line_from_sprite(i);
            std::cout << "\033[0m";

            for (int j = 0; j < space_number; j++) {
                std::cout << " ";
            }

            rgb_triplet = _board[right_value]->return_rgb();
            std::cout << "\033[38;2;" << rgb_triplet[0] << ";" << rgb_triplet[1] << ";" << rgb_triplet[2] << "m";
            std::cout << _board[right_value]->return_line_from_sprite(i);
            std::cout << "\033[0m";
            std::cout << std::endl;
        }

        left_value--;
        right_value++;
    }

    // Last line

    for (int i = 0; i < TILE_SPRITE_SIZE; i++) {
        for (int j = bottom_left; j >= 0; j--) {

            std::array<int, 3> rgb_triplet = _board[j]->return_rgb();
            std::cout << "\033[38;2;" << rgb_triplet[0] << ";" << rgb_triplet[1] << ";" << rgb_triplet[2] << "m";
            std::cout << _board[j]->return_line_from_sprite(i);
            std::cout << "\033[0m";

        }
        std::cout << std::endl;
    }
}

void CGameManager::eliminatePlayer(int player_id) {
    std::cout << _players[player_id] << " est maintenant éliminé.\n";
    _remainingPlayers[player_id] = eliminated;
    for (int i = 0 ; i < _board_size ; i++) {
        if (_board[i]->isOwner(player_id)) {
            do {
                _board[i]->downgrade(_players[player_id]);
            }
            while (_board[i]->isOwner(player_id));
        }
    }
}

int CGameManager::howManyRemain() {
    int players_left = 0;
    for (int i = 0 ; i < _nb_players ; i++) {
        if (_remainingPlayers[i] == remaining) {
            players_left++;
        }
    }
    return players_left;
}

EPlayResult CGameManager::playTurn(int player_id) {
    return _board[_player_positions[player_id]]->play(_players, player_id);
}

void CGameManager::printPlayerMoney(int player_id) {
    _players[player_id].printMoney();
}

std::array<int, 2> CGameManager::rollDicePlayer(int player_id) {
    return _players[player_id].rollDices();
}

bool CGameManager::isPlayerInPrison(int player_id) {
    return _players[player_id].isInPrison();
}

void CGameManager::playerSpendTurnInPrison(int player_id) {
    _players[player_id].spendTurnInPrison();
}

void CGameManager::movePlayerToPrison(int player_id) {
    _player_positions[player_id] = _prison_position;
}

void CGameManager::printPlayerTurn(int player_id) {
    std::cout << "Tour de : " <<  _players[player_id] << '\n';
}

void CGameManager::updateSpritePlayer(int player_id, EMovementStatus status) {
    _board[_player_positions[player_id]]->updateSprite(player_id, status);
}

void CGameManager::movePlayerForward(int player_id) {
    int destination = _player_positions[player_id] + _players[player_id].getLastRollTotal();

    if (destination >= _board_size) {
        _player_positions[player_id] = 0;
        if (destination % _board_size != 0) {
            playTurn(player_id);
        }
    }

    _player_positions[player_id] = destination % _board_size;
}

bool CGameManager::isPlayerEliminated(int player_id) {
    return _remainingPlayers[player_id] == eliminated;
}

void CGameManager::startPrisonTimerPlayer(int player_id) {
    _players[player_id].startPrisonTimer();
}

void CGameManager::updateMonopolies() {
    const std::array<int, 3> white_rgb = {255, 255, 255};
    std::map<std::array<int, 3>, std::vector<std::shared_ptr<CTile>>> tiles_by_color;
    for (const auto& tile : _board) {
        const auto color = tile->return_rgb();
        if (color != white_rgb) {
            tiles_by_color[color].push_back(tile);
        }
    }

    for (const auto& color_group : tiles_by_color) {
        color_group.second.front()->checkMonopoly(color_group.second);
    }
}

void CGameManager::listPosessions(int player_id) {
    for (int i = 0 ; i < _board_size ; i++) {
        if (_board[i]->isOwner(player_id)) {
            std::cout << i << " : ";
            _board[i]->printInfos();
        }
    }
}

void CGameManager::checkBankruptcy() {
    for (int i = 0 ; i < _nb_players ; i++) {
        if (_players[i].isBankrupt() && _remainingPlayers[i] != eliminated) { // Start bankruptcy process
            std::cout << _players[i] << ", vous êtes en banqueroute ! Votre solde actuel :\n";
            _players[i].printMoney();
            std::cout << "Voici vos possessions : \n";
            listPosessions(i);
            std::cout << "Laquelle voulez-vous vendre ? Entrez le numéro associé ou A pour abandonner.\n";
            std::string answer;
            do {
                std::cin >> answer;
                if (answer == "A") {
                    eliminatePlayer(i);
                }
                else if (std::stoi(answer) >= 0 && std::stoi(answer) < _board_size) {
                    if (_board[std::stoi(answer)]->isOwner(i)) {
                        _board[std::stoi(answer)]->downgrade(_players[i]);
                    }
                    else {
                        std::cout << "Cette propriété ne vous appartient pas.\n";
                    }
                }
                else {
                    std::cout << "Veuillez entrer une réponse valide.\n";
                }
            }
            while (_players[i].isBankrupt() && answer != "A");
        }
    }
}

void CGameManager::auctionTilePlayer(int player_id) {
    _board[_player_positions[player_id]]->auction(_players);
}

bool CGameManager::hasPlayerMortgages(int player_id) {
    for (int i = 0 ; i < _board_size ; i++) {
        if (_board[i]->isOwner(player_id) && _board[i]->isMortgaged()) {
            return true;
        }
    }
    return false;
}

void CGameManager::handleMortgages(int player_id) {
    if (hasPlayerMortgages(player_id)) {
        int answer;
        do {
            std::cout << "Vous avez une ou plusieurs propriétés hypothéquée(s) !\n";
            printPlayerMortgages(player_id);
            std::cout << "Veuillez entrer la position à racheter ou -1 si vous ne voulez en racheter aucune.\n";
            std::cin >> answer;
            if (answer >= 0 && answer < _board_size) {
                if (_board[answer]->isOwner(player_id)) {
                    bool has_bought_back = _board[answer]->buyBack(_players[player_id]);
                    if (has_bought_back) {
                        std::cout << "Propriété rachetée !\n";
                    }
                    else {
                        std::cout << "Vous n'avez pas assez d'argent pour racheter cette propriété !\n";
                    }
                }
                else {
                    std::cout << "Cette propriété ne vous appartient pas.\n";
                }
            }
            else {
                std::cout << "Veuillez entrer une réponse valide.\n";
            }
        }
        while (answer != -1 && hasPlayerMortgages(player_id));
    }
}

void CGameManager::payForMaintenance(int player_id, int house_fee, int hotel_fee) {
    int total = 0;
    std::array<int, 3> white_array = {255, 255, 255};

    for (const auto& tile : _board) {
        if (tile->isOwner(player_id)) {
            if (tile->return_rgb() != white_array)
                total += tile->maintenanceCost(house_fee, hotel_fee);
        }
    }

    std::cout << "Vous payez " << total << " euros de frais d'entretien.\n";
    _players[player_id].pay(total);
}

void CGameManager::printPlayerMortgages(int player_id) {
    for (int i = 0 ; i < _board_size ; i++) {
        if (_board[i]->isOwner(player_id) && _board[i]->isMortgaged()) {
            _board[i]->printInfos();
        }
    }
}

void CGameManager::chanceCardForPlayer(int player_id) {
    static std::mt19937 g{std::random_device{}()};
    int chance_card_draw = std::uniform_int_distribution<>{0, CHANCE_CARDS}(g);
    switch(chance_card_draw) {
        case 0: {
            std::cout << "Avancez jusqu'à la case départ. Touchez un salaire\n";
            updateSpritePlayer(player_id, leaving);
            _player_positions[player_id] = 0;
            updateSpritePlayer(player_id, arriving);
            playTurn(player_id);

            break;
        }
        case 1: {
            std::cout << "Rendez-vous vers une rue aléatoire !\n";
            updateSpritePlayer(player_id, leaving);
            movePlayerToRandomAvenue(player_id);
            updateSpritePlayer(player_id, arriving);
            break;
        }
        case 2: {
            std::cout << "Vous avancez vers une case aléatoire...\n";
            _players[player_id].rollDices();
            updateSpritePlayer(player_id, leaving);
            movePlayerForward(player_id);
            updateSpritePlayer(player_id, arriving);
            break;
        }
        case 3: {
            std::cout << "Reculez de trois cases.\n";
            updateSpritePlayer(player_id, leaving);
            movePlayerBackwards(player_id, 3);
            updateSpritePlayer(player_id, arriving);
            break;
        }
        case 4: {
            std::cout << "Allez en prison. Rendez-vous directement à la prison. Ne passez pas par la case départ, ne gagnez aucun salaire.\n";
            updateSpritePlayer(player_id, leaving);
            movePlayerToPrison(player_id);
            updateSpritePlayer(player_id, arriving);
            startPrisonTimerPlayer(player_id);
            break;
        }
        case 5: {
            std::cout << "Vous êtes libéré de prison. Cette carte peut être conservée jusqu'à ce qu'elle soit utilisée ou vendue.\n";
            _players[player_id].gainGetOutJailCard();
            break;
        }
        case 6 : {
            std::cout << "Vous êtes imposé pour les réparations de voirie à raison de 40 euros par maison et 115 euros par hôtel.\n";
            payForMaintenance(player_id, 40, 115);
            break;
        }
        case 7: {
            std::cout << "Faites des réparations dans toutes vos maisons. Versez pour chaque maison 25 euros, et pour chaque hôtel 100 euros.\n";
            payForMaintenance(player_id, 25, 100);
            break;
        }
        case 8: {
            std::cout << "Amende pour excès de vitesse : payez 15 euros.\n";
            _players[player_id].pay(15);
            break;
        }
        case 9: {
            std::cout << "Amende pour ivresse : payez 20 euros.\n";
            _players[player_id].pay(20);
            break;
        }
        case 10: {
            std::cout << "Payez pour frais de scolarité : euros.\n";
            _players[player_id].pay(150);
            break;
        }
        case 11: {
            std::cout << "La banque vous verse un dividende de 50 euros.\n";
            _players[player_id].gain(50);
            break;
        }
        case 12: {
            std::cout << "Votre immeuble et votre prêt rapportent : touchez 150 euros.\n";
            _players[player_id].gain(150);
            break;
        }
        case 13: {
            std::cout << "Vous avez gagné le prix des mots croisés : recevez 100 euros.\n";
            _players[player_id].gain(100);
            break;
        }
        default: {
            std::cout << "Bizarre.\n";
            break;
        }
    }
}

void CGameManager::movePlayerToRandomAvenue(int player_id) {
    static std::mt19937 g{std::random_device{}()};
    std::array<int, 3> white_arr = {255, 255, 255};
    int random_position;
    do {
        random_position = std::uniform_int_distribution<>{0, _board_size - 1}(g);
    }
    while (_board[random_position]->return_rgb() == white_arr);

    _player_positions[player_id] = random_position;

    EPlayResult additional_instruction = playTurn(player_id);
    if (additional_instruction == launch_auction){
            auctionTilePlayer(player_id);
    }
    else if (additional_instruction == chance) {
        chanceCardForPlayer(player_id);
    }
    else if (additional_instruction == community_chest) {
        communityChestForPlayer(player_id);
    }

    printPlayerMoney(player_id);
}

void CGameManager::movePlayerBackwards(int player_id, int tiles) {
    int destination = (_player_positions[player_id] - tiles) % _board_size;
    if (destination < 0) {
        destination += _board_size;
    }
    _player_positions[player_id] = destination;

    EPlayResult additional_instruction = playTurn(player_id);
    if (additional_instruction == launch_auction){
            auctionTilePlayer(player_id);
    }
    else if (additional_instruction == chance) {
        chanceCardForPlayer(player_id);
    }
    else if (additional_instruction == community_chest) {
        communityChestForPlayer(player_id);
    }

    printPlayerMoney(player_id);
}

void CGameManager::communityChestForPlayer(int player_id) {
    static std::mt19937 g{std::random_device{}()};
    int community_card_draw = std::uniform_int_distribution<>{0, COMMUNITY_CARDS}(g);
    switch(community_card_draw) {
        case 0: {
            std::cout << "Placez vous sur la case départ. Touchez un salaire\n";
            _player_positions[player_id] = 0;
            playTurn(player_id);
            break;
        }
        case 1: {
            std::cout << "Retournez à la première case.\n";
            updateSpritePlayer(player_id, leaving);
            _player_positions[player_id] = 1;
            updateSpritePlayer(player_id, arriving);
            EPlayResult additional_instruction = playTurn(player_id);
            if (additional_instruction == launch_auction){
                auctionTilePlayer(player_id);
            }
            else if (additional_instruction == chance) {
                chanceCardForPlayer(player_id);
            }
            else if (additional_instruction == community_chest) {
                communityChestForPlayer(player_id);
            }
            printPlayerMoney(player_id);
            break;
        }
        case 2: {
            std::cout << "Aller en prison. Rendez-vous directement à la prison. Ne passez pas par la case départ, ne gagnez aucun salaire.\n";
            updateSpritePlayer(player_id, leaving);
            movePlayerToPrison(player_id);
            updateSpritePlayer(player_id, arriving);
            startPrisonTimerPlayer(player_id);
            break;
        }
        case 3: {
            std::cout << "Vous êtes libéré de prison. Cette carte peut être conservée jusqu'à ce qu'elle soit utilisée ou vendue.\n";
            _players[player_id].gainGetOutJailCard();
            break;
        }
        case 4: {
            std::cout << "Erreur de la banque en votre faveur : recevez 200 euros.\n";
            _players[player_id].gain(200);
            break;
        }
        case 5: {
            std::cout << "Recevez votre revenu annuel : 100 euros.\n";
            _players[player_id].gain(100);
            break;
        }
        case 6: {
            std::cout << "Héritage : vous touchez 100 euros.\n";
            _players[player_id].gain(100);
            break;
        }
        case 7: {
            std::cout << "La vente de votre stock vous rapporte 50 euros.\n";
            _players[player_id].gain(50);
            break;
        }
        case 8: {
            std::cout << "Intérêts sur l'emprunt à 7% : recevez 25 euros.\n";
            _players[player_id].gain(25);
            break;
        }
        case 9: {
            std::cout << "Les contributions vous remboursent 20 euros.\n";
            _players[player_id].gain(20);
            break;
        }
        case 10: {
            std::cout << "C'est votre anniversaire ! Chaque joueur vous donne 10 euros.\n";
            for (int i = 0 ; i < _nb_players ; i++) {
                if (isPlayerEliminated(i) == false && i != player_id) {
                    _players[i].pay(10);
                    _players[player_id].gain(10);
                }
            }
            break;
        }
        case 11: {
            std::cout << "Vous avez gagné le 2e Prix de Beauté : recevez 10 euros.\n";
            _players[player_id].gain(20);
            break;
        }
        case 12: {
            std::cout << "Payez votre Police d'Assurance : 50 euros.\n";
            _players[player_id].pay(50);
            break;
        }
        case 13: {
            std::cout << "Payez la note du médecin : 50 euros.\n";
            _players[player_id].pay(50);
            break;
        }
        default: {
            std::cout << "Bizarre.\n";
            break;
        }
    }
}

CPlayer CGameManager::returnWinner() {
    if (howManyRemain() != 1) {
        throw std::logic_error("Il ne devrait rester qu'un seul joueur.");
    }
    for (int i = 0 ; i < static_cast<int>(_players.size()) ; i++)  {
        if (_remainingPlayers[i] == remaining) {
            return _players[i];
        }
    }
    throw std::logic_error("Aucun joueur restant.");
}
