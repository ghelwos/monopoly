#pragma once
#include "CPlayer.hpp"
#include "CTile.hpp"
#include <memory>
#include <vector>

class CGameManager {
private:
    std::vector<CPlayer> _players;
    std::vector<std::shared_ptr<CTile>> _board;
    std::vector<int> _remainingPlayers; // Vector _players sized, contains 1 if indexed player is still remaining, 0 if not
public:
    CGameManager(const std::vector<CPlayer>& players, const std::vector<std::shared_ptr<CTile>>& board);
    void printBoard();
    void eliminatePlayer(int player_id);
    void playTile(int player_id, int position);
    int howManyRemain();
    void printPlayerMoney(int player_id); // DEBUG FONCTION, PUT IN COMMENT
    void rollDicePlayer(int player_id);
    bool isPlayerInPrison(int player_id);
    void playerSpendTurnInPrison(int player_id);
};