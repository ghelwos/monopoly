#include "CGameManager.hpp"
#include <iostream>
#include <map>
#define TILE_SPRITE_SIZE 5

CGameManager::CGameManager(const std::vector<CPlayer>& players, const std::vector<std::shared_ptr<CTile>>& board, int prison_position) {  
    _players = players;
    _board = board;
    _remainingPlayers.assign(_players.size(), remaining);
    _prison_position = prison_position;
    _player_positions.assign(_players.size(), 0);
}

void CGameManager::printBoard() {
    // First line
    int n = _board.size();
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
    for (int i = 0 ; i < static_cast<int>(_board.size()) ; i++) {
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
    for (int i = 0 ; i < static_cast<int>(_players.size()) ; i++) {
        if (_remainingPlayers[i] == remaining) {
            players_left++;
        }
    }
    return players_left;
}

bool CGameManager::playTurn(int player_id) {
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

    if (destination >= static_cast<int>(_board.size())) {
        _player_positions[player_id] = 0;
        if (destination % _board.size() != 0) {
            playTurn(player_id);
        }
    }

    _player_positions[player_id] = destination % _board.size();
}

bool CGameManager::isPlayerEliminated(int player_id) {
    return (_remainingPlayers[player_id] == 0);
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
    for (int i = 0 ; i < static_cast<int>(_board.size()) ; i++) {
        if (_board[i]->isOwner(player_id)) {
            std::cout << i << " ";
            _board[i]->printInfos();
        }
    }
}

void CGameManager::checkBankruptcy() {
    for (int i = 0 ; i < static_cast<int>(_players.size()) ; i++) {
        if (_players[i].isBankrupt()) { // Start bankruptcy process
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
                else if (std::stoi(answer) >= 0 && std::stoi(answer) < static_cast<int>(_board.size())) {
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
    for (int i = 0 ; i < static_cast<int>(_board.size()) ; i++) {
        if (_board[i]->isOwner(player_id) && _board[i]->isMortgaged()) {
            return true;
        }
    }
    return false;
}

void CGameManager::handleMortgages(int player_id) {
    if (hasPlayerMortgages(player_id)) {
        std::string answer;
        do {
            std::cout << "Vous avez une ou plusieurs propriétés hypothéquée(s) !\n";
            printPlayerMortgages(player_id);
            std::cout << "Veuillez entrer la position à racheter ou Q si vous ne voulez en racheter aucune.\n";
            std::cin >> answer;
            if (std::stoi(answer) >= 0 && std::stoi(answer) < static_cast<int>(_board.size())) {
                if (_board[std::stoi(answer)]->isOwner(player_id)) {
                    bool has_bought_back = _board[std::stoi(answer)]->buyBack(_players[player_id]);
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
        while (answer != "Q" && hasPlayerMortgages(player_id));
    }
}

void CGameManager::printPlayerMortgages(int player_id) {
    for (int i = 0 ; i < static_cast<int>(_board.size()) ; i++) {
        if (_board[i]->isOwner(player_id) && _board[i]->isMortgaged()) {
            _board[i]->printInfos();
        }
    }
}