#include "CStation.hpp"
#include "CStart.hpp"
#include "CCommunityChest.hpp"
#include "CChance.hpp"
#include "CTax.hpp"
#include "CPrison.hpp"
#include "CCommunityChest.hpp"
#include "CGTPrison.hpp"
#include "CAvenue.hpp"
#include "CFreeParking.hpp"
#include "CCompany.hpp"
#include "CGameManager.hpp"
#include "CPlayer.hpp"
#include <string>
#include <vector>
#include <array>
#include <fstream>
#include <sstream>
#include <iostream>
#include <chrono>
#include <thread>
#define BASE_MONEY 1500

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::cerr << "Usage: monopoly <configuration.csv>" << std::endl;
        return 1;
    }

    // Changes the console output code page to UTF-8 on Windows to support special characters
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    // Reading configuration file
    std::string path = argv[1];

    std::vector<std::vector<std::string>> rows;

    std::ifstream file(path);
    if (!file) {
        std::cerr << "Impossible d'ouvrir le fichier : " << path << std::endl;
        return 1;
    }
    std::string line;

    bool first_line = true;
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
    int prison_position;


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
            prison_position = current_line;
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
    
    // Initializing players
    std::cout << "Combien de joueurs ? (2-6)" << std::endl;
    int num_players;
    do {
        std::cin >> num_players;
        if (num_players < 2 || num_players > 6) {
            std::cout << "Veuillez entrer un nombre valide.\n";
        }
    }
    while (num_players < 2 || num_players > 6);

    std::vector<CPlayer> players;
    for (int i = 0; i < num_players; i++) {
        std::cout << "Nom du joueur " << i << " : ";
        std::string player_name;
        std::cin >> player_name;
        CPlayer player(player_name, BASE_MONEY);
        players.push_back(player);
    }

    // Initializing game manager
    CGameManager game_manager(players, board, prison_position);

    // Start of the main loop
    int player_turn = 0;
    int previous_turn = -1;
    for (int i = 0 ; i < num_players ; i++) {
        game_manager.updateSpritePlayer(i, arriving);
    }

    while (game_manager.howManyRemain() != 1) {
        std::string user_input;
        std::array<int, 2> current_dice = {0, 0};
        bool rolled_dice = false;
        if (game_manager.isPlayerInPrison(player_turn)) {
            std::cout << "\x1B[2J\x1B[H" << std::flush;
            game_manager.printPlayerTurn(player_turn);
            game_manager.printPlayerMoney(player_turn);
            game_manager.movePlayerToPrison(player_turn);
            game_manager.updateSpritePlayer(player_turn, arriving);
            game_manager.playerSpendTurnInPrison(player_turn);
            std::cout << "Appuyez sur n'importe quelle touche pour continuer...\n";
            std::cin >> user_input;
        }
        else {
            std::cout << "\x1B[2J\x1B[H" << std::flush;
            game_manager.printPlayerTurn(player_turn);
            game_manager.printPlayerMoney(player_turn);

            game_manager.handleMortgages(player_turn);

            std::cout << "On lance les dés !\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(2000));
            current_dice = game_manager.rollDicePlayer(player_turn);
            rolled_dice = true;
            std::cout << current_dice[0] << " et " << current_dice[1] << ".\n";
            game_manager.updateSpritePlayer(player_turn, leaving);
            game_manager.movePlayerForward(player_turn);
            game_manager.updateSpritePlayer(player_turn, arriving);
            game_manager.printBoard();

            EPlayResult additional_instruction = game_manager.playTurn(player_turn);
            if (additional_instruction == launch_auction){
                game_manager.auctionTilePlayer(player_turn);
            }
            else if (additional_instruction == chance) {
                game_manager.chanceCardForPlayer(player_turn);
            }
            else if (additional_instruction == community_chest) {
                game_manager.communityChestForPlayer(player_turn);
            }

            game_manager.printPlayerMoney(player_turn);
            std::cout << "Appuyez sur n'importe quelle touche pour continuer...\n";
            std::cin >> user_input;
        }

        // Handling bankruptcy for all players.
        game_manager.checkBankruptcy();

        // Handling monopoly statues of streets.
        game_manager.updateMonopolies();

        // Handling which player is going to play next.
        bool plays_again = false;
        if (rolled_dice && current_dice[0] == current_dice[1]) {
            if (player_turn == previous_turn) {
                std::cout << "Deux doubles, allez en prison !!!\n";
                game_manager.updateSpritePlayer(player_turn, leaving);
                game_manager.movePlayerToPrison(player_turn);
                game_manager.startPrisonTimerPlayer(player_turn);
                plays_again = false;
            }
            else {
                std::cout << "Quelle chance, vous rejouez !\n";
                plays_again = true;
            }
        }
        if (plays_again == true) {
            previous_turn = player_turn;
        }
        else {
            if (game_manager.howManyRemain() > 1) {
                previous_turn = player_turn;
                do {
                    player_turn = (player_turn + 1) % num_players;
                } 
                while (game_manager.isPlayerEliminated(player_turn));
            }
        }
    }
}