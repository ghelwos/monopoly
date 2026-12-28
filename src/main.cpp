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

    for (const auto& row : rows) {
        if (row[0] == "depart") {
            CStart* start_tile = new CStart(std::stoi(row[1]));
            board.push_back(std::shared_ptr<CTile>(start_tile));
        }
        if (row[0] == "rue") {
            std::array<int, 6> rent_values = {std::stoi(row[3]), std::stoi(row[4]), std::stoi(row[5]), std::stoi(row[6]), std::stoi(row[7]), std::stoi(row[8])};
            CAvenue* avenue_tile = new CAvenue(row[1], std::stoi(row[2]), rent_values, std::stoi(row[9]), std::stoi(row[10]), row[11]);
            board.push_back(std::shared_ptr<CTile>(avenue_tile));
        }
        if (row[0] == "caisse de communaute") {
            CCommunityChest* community_chest_tile = new CCommunityChest();
            board.push_back(std::shared_ptr<CTile>(community_chest_tile));
        }
        if (row[0] == "taxe") {
            CTax* tax_tile = new CTax(std::stoi(row[1]));
            board.push_back(std::shared_ptr<CTile>(tax_tile));
        }
        if (row[0] == "gare") {
            std::array<int, 4> rent_values = {std::stoi(row[3]), std::stoi(row[4]), std::stoi(row[5]), std::stoi(row[6])};
            CStation* station_tile = new CStation(row[1], std::stoi(row[2]), rent_values, std::stoi(row[7]));
            board.push_back(std::shared_ptr<CTile>(station_tile));
        }
        if (row[0] == "chance") {
            CChance* chance_tile = new CChance();
            board.push_back(std::shared_ptr<CTile>(chance_tile));
        }
        if (row[0] == "prison") {
            CPrison* prison_tile = new CPrison(std::stoi(row[1]));
            board.push_back(std::shared_ptr<CTile>(prison_tile));
        }
        if (row[0] == "parc gratuit") {
            CFreeParking* free_parking_tile = new CFreeParking();
            board.push_back(std::shared_ptr<CTile>(free_parking_tile));
        }
        if (row[0] == "compagnie") {
            std::array<int, 2> rent_values = {std::stoi(row[3]), std::stoi(row[4])};
            CCompany* company_tile = new CCompany(row[1], std::stoi(row[2]), rent_values, std::stoi(row[5]));
            board.push_back(std::shared_ptr<CTile>(company_tile));
        }
        if (row[0] == "allez en prison") {
            CGTPrison* go_to_prison_tile = new CGTPrison();
            board.push_back(std::shared_ptr<CTile>(go_to_prison_tile));
        }
    }

    std::cout << "Plateau initialisé." << std::endl;
    
    // Initializing players
    std::cout << "Combien de joueurs ? (2-6)" << std::endl;
    int num_players;
    std::cin >> num_players;

    std::vector<CPlayer> players;
    for (int i = 0; i < num_players; i++) {
        std::cout << "Nom du joueur " << i << " : ";
        std::string player_name;
        std::cin >> player_name;
        CPlayer player(player_name, BASE_MONEY);
        players.push_back(player);
    }

    // Initializing game manager
    CGameManager game_manager(players, board);

    // Start of the main loop
    /*
    int player_turn = 0;
    while (game_manager.howManyRemain() != 1) {
        

        // Next player plays
        if (player_turn == game_manager.howManyRemain() - 1) {
            player_turn = 0;
        }
        else {
            player_turn++;
        }
    }
    */

    // DEBUG LOOP
    std::vector<std::shared_ptr<CTile>> debug_board;

    std::array<int, 6> rent_values = {10, 20, 30, 40, 50, 60};
    CAvenue *avenue_tile = new CAvenue("rue A", 100, rent_values, 100, 10, "#55A555");
    avenue_tile->makeMonopoly();
    debug_board.push_back(std::shared_ptr<CTile>(avenue_tile));

    rent_values = {10, 20, 30, 40, 50, 60};
    avenue_tile = new CAvenue("rue B", 100, rent_values, 100, 10, "#55A555");
    debug_board.push_back(std::shared_ptr<CTile>(avenue_tile));

    rent_values = {10, 20, 30, 40, 50, 60};
    avenue_tile = new CAvenue("rue C", 100, rent_values, 100, 10, "#55A555");
    debug_board.push_back(std::shared_ptr<CTile>(avenue_tile));

    CFreeParking* fp_tile = new CFreeParking();
    for (int i = 0 ; i < 5 ; i++) {
        debug_board.push_back(std::shared_ptr<CTile>(fp_tile));
    }

    std::vector<CPlayer> debug_players;

    for (int i = 0; i < 2; i++)
    {
        std::cout << "Nom du joueur [DEBUG]" << i << " : ";
        std::string player_name;
        std::cin >> player_name;
        CPlayer player(player_name, 8000);
        debug_players.push_back(player);
    }

    CGameManager debug_gm(debug_players, debug_board);

    int playerTurn = 0;
    while(true) {
        debug_gm.playTile(playerTurn, 0);
        debug_gm.printPlayerMoney(playerTurn);

        if (playerTurn == 0) {
            playerTurn = 1;
        }
        else {
            playerTurn = 0;
        }

        std::cout << std::endl;
    }
}