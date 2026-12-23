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
#include <string>
#include <vector>
#include <array>
#include <fstream>
#include <sstream>

int main(int argc, char *argv[])
{
    argc--;
    argv++;

    // Reading configuration file
    std::string config_file = argv[0];

    std::vector<std::vector<std::string>> rows;

    std::ifstream file(config_file);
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
            CPrison* prison_tile = new CPrison();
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
}