#include "CStation.hpp"
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

int main(int argc, char *argv[])
{

    // Reading configuration file
    std::string config_file = argv[1];

    std::vector<std::vector<std::string>> rows;

    std::ifstream file(config_file);
    std::string line;

    bool first_line = true;
    while (std::getline(file, line)) {
        if (first_line && line.rfind("\xEF\xBB\xBF", 0) == 0) line.erase(0, 3); // Vérification de la présence du BOM UTF-8 et suppression si présent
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
        
    }
}