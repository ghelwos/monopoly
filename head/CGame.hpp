#pragma once
#include "CGameManager.hpp"
#include <fstream>
#include <sstream>
#include <chrono>
#include <thread>
#include <iostream>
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
#define BASE_MONEY 1500

enum EGameState {error, finished, running};

class CGame {
private:
    EGameState _state = error;
    std::ifstream openFile(std::string path);
    int _prison_position = -1;
    std::vector<CPlayer> playerInitializer();
    std::vector<std::shared_ptr<CTile>> parseFile(std::string path);
    std::vector<std::shared_ptr<CTile>> _board;
    int _num_players = 0;
    std::vector<CPlayer> _players;
    CGameManager _game_manager;
    void putPlayersOnStart();
    int _player_turn;
    int _previous_turn;
    bool _rolled_dice;
    std::array<int, 2> _current_dice;
    void updateGameState();
    void updatePlayerTurn();
    bool shouldBeRunning();
    void run();
    void printWinnerCongrats();

public:
    CGame(std::string path);
    void launch();
};