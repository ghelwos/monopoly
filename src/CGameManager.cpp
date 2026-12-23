#include "CGameManager.hpp"

CGameManager::CGameManager(const std::vector<CPlayer>& players, const std::vector<std::shared_ptr<CTile>>& board) {  
    _players = players;
    _board = board;
}