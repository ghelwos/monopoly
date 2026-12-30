#include "CGame.hpp"

CGame::CGame(std::string path): _board(parseFile(path)), _players(playerInitializer()), _game_manager(_players, _board, _prison_position) {
    if (_state != error) {
        _state = running;
        putPlayersOnStart();
    }
    _player_turn = 0;
    _previous_turn = -1;
}

std::ifstream CGame::openFile(std::string path) {
    std::vector<std::vector<std::string>> rows;

    std::ifstream file(path);
    if (!file) {
        std::cerr << "Impossible d'ouvrir le fichier : " << path << std::endl;
        _state = error;
    }
    else {
        _state = running;
    }
    return file;
}

std::vector<std::shared_ptr<CTile>> CGame::parseFile(std::string path) {
    bool first_line = true;
    std::ifstream file = openFile(path);
    std::string line;
    std::vector<std::vector<std::string>> rows;

    while (std::getline(file, line)) {
        if (first_line && line.rfind("\xEF\xBB\xBF", 0) == 0) line.erase(0, 3); // Check for BOM and remove it
        first_line = false;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::vector<std::string> fields;
        std::stringstream ss(line);
        std::string f;
        while (std::getline(ss, f, ';')) fields.push_back(f);
        rows.push_back(std::move(fields));
    }

    // Initializing the board with tiles
    std::vector<std::shared_ptr<CTile>> board;
    int current_line = 0;


    for (const auto& row : rows) {
        if (row[0] == "depart") {
            CStart* start_tile = new CStart(std::stoi(row[1]));
            board.push_back(std::shared_ptr<CTile>(start_tile));
        }
        else if (row[0] == "rue") {
            std::array<int, 6> rent_values = {std::stoi(row[3]), std::stoi(row[4]), std::stoi(row[5]), std::stoi(row[6]), std::stoi(row[7]), std::stoi(row[8])};
            CAvenue* avenue_tile = new CAvenue(row[1], std::stoi(row[2]), rent_values, std::stoi(row[9]), std::stoi(row[10]), row[11]);
            board.push_back(std::shared_ptr<CTile>(avenue_tile));
        }
        else if (row[0] == "caisse de communaute") {
            CCommunityChest* community_chest_tile = new CCommunityChest();
            board.push_back(std::shared_ptr<CTile>(community_chest_tile));
        }
        else if (row[0] == "taxe") {
            CTax* tax_tile = new CTax(std::stoi(row[1]));
            board.push_back(std::shared_ptr<CTile>(tax_tile));
        }
        else if (row[0] == "gare") {
            std::array<int, 4> rent_values = {std::stoi(row[3]), std::stoi(row[4]), std::stoi(row[5]), std::stoi(row[6])};
            CStation* station_tile = new CStation(row[1], std::stoi(row[2]), rent_values, std::stoi(row[7]));
            board.push_back(std::shared_ptr<CTile>(station_tile));
        }
        else if (row[0] == "chance") {
            CChance* chance_tile = new CChance();
            board.push_back(std::shared_ptr<CTile>(chance_tile));
        }
        else if (row[0] == "prison") {
            CPrison* prison_tile = new CPrison(std::stoi(row[1]));
            board.push_back(std::shared_ptr<CTile>(prison_tile));
            _prison_position = current_line;
        }
        else if (row[0] == "parc gratuit") {
            CFreeParking* free_parking_tile = new CFreeParking();
            board.push_back(std::shared_ptr<CTile>(free_parking_tile));
        }
        else if (row[0] == "compagnie") {
            std::array<int, 2> rent_values = {std::stoi(row[3]), std::stoi(row[4])};
            CCompany* company_tile = new CCompany(row[1], std::stoi(row[2]), rent_values, std::stoi(row[5]));
            board.push_back(std::shared_ptr<CTile>(company_tile));
        }
        else if (row[0] == "allez en prison") {
            CGTPrison* go_to_prison_tile = new CGTPrison();
            board.push_back(std::shared_ptr<CTile>(go_to_prison_tile));
        }
        current_line++;
    }

    std::cout << "Plateau initialisé." << std::endl;

    return board;
}

std::vector<CPlayer> CGame::playerInitializer() {
    if (_state == error) {
        return {};
    }

    std::cout << "Combien de joueurs ? (2-6)" << std::endl;
    do {
        std::cin >> _num_players;
        if (_num_players < 2 || _num_players > 6) {
            std::cout << "Veuillez entrer un nombre valide.\n";
        }
    }
    while (_num_players < 2 || _num_players > 6);

    std::vector<CPlayer> players;
    for (int i = 0; i < _num_players; i++) {
        std::cout << "Nom du joueur " << i << " : ";
        std::string player_name;
        std::cin >> player_name;
        CPlayer player(player_name, BASE_MONEY);
        players.push_back(player);
    }

    return players;
}

void CGame::putPlayersOnStart() {
    for (int i = 0 ; i < _game_manager.howManyRemain() ; i++) {
        _game_manager.updateSpritePlayer(i, arriving);
    }
}

bool CGame::shouldBeRunning() {
    return _state == running;
}

void CGame::run() {
    std::string user_input;
    _current_dice = {0, 0};
    _rolled_dice = false;
    if (_game_manager.isPlayerInPrison(_player_turn)) {
        std::cout << "\x1B[2J\x1B[H" << std::flush;
        _game_manager.printPlayerTurn(_player_turn);
        _game_manager.printPlayerMoney(_player_turn);
        _game_manager.movePlayerToPrison(_player_turn);
        _game_manager.updateSpritePlayer(_player_turn, arriving);
        _game_manager.playerSpendTurnInPrison(_player_turn);
        std::cout << "Appuyez sur n'importe quelle touche pour continuer...\n";
        std::cin >> user_input;
    }
    else {
        std::cout << "\x1B[2J\x1B[H" << std::flush;
        _game_manager.printPlayerTurn(_player_turn);
        _game_manager.printPlayerMoney(_player_turn);

        _game_manager.handleMortgages(_player_turn);

        std::cout << "On lance les dés !\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        _current_dice = _game_manager.rollDicePlayer(_player_turn);
        _rolled_dice = true;
        std::cout << _current_dice[0] << " et " << _current_dice[1] << ".\n";
        _game_manager.updateSpritePlayer(_player_turn, leaving);
        _game_manager.movePlayerForward(_player_turn);
        _game_manager.updateSpritePlayer(_player_turn, arriving);
        _game_manager.printBoard();

        EPlayResult additional_instruction = _game_manager.playTurn(_player_turn);
        if (additional_instruction == launch_auction){
            _game_manager.auctionTilePlayer(_player_turn);
        }
        else if (additional_instruction == chance) {
            _game_manager.chanceCardForPlayer(_player_turn);
        }
        else if (additional_instruction == community_chest) {
            _game_manager.communityChestForPlayer(_player_turn);
        }

        _game_manager.printPlayerMoney(_player_turn);
        std::cout << "Appuyez sur n'importe quelle touche pour continuer...\n";
        std::cin >> user_input;
    }

    // Handling bankruptcy for all players.
    _game_manager.checkBankruptcy();

    // Handling monopoly statues of streets.
    _game_manager.updateMonopolies();

    updateGameState();
    updatePlayerTurn();
}

void CGame::updateGameState() {
    if (_game_manager.howManyRemain() == 1) {
        _state = finished;
    }
}

void CGame::updatePlayerTurn() {
    bool plays_again = false;
        if (_rolled_dice && _current_dice[0] == _current_dice[1]) {
            if (_player_turn == _previous_turn) {
                std::cout << "Deux doubles, allez en prison !!!\n";
                _game_manager.updateSpritePlayer(_player_turn, leaving);
                _game_manager.movePlayerToPrison(_player_turn);
                _game_manager.startPrisonTimerPlayer(_player_turn);
                plays_again = false;
            }
            else {
                std::cout << "Quelle chance, vous rejouez !\n";
                plays_again = true;
            }
        }
        if (plays_again == true) {
            _previous_turn = _player_turn;
        }
        else {
            if (_game_manager.howManyRemain() > 1) {
                _previous_turn = _player_turn;
                do {
                    _player_turn = (_player_turn + 1) % _num_players;
                } 
                while (_game_manager.isPlayerEliminated(_player_turn));
            }
        }
}

void CGame::printWinnerCongrats() {
    if (_state == finished) {
        std::cout << "Félicitations " << _game_manager.returnWinner() << " ! Vous avez gagné le monopoly !\n";
    }
}

void CGame::launch() {
    while (shouldBeRunning()) {
        run();
    }

    printWinnerCongrats();
}