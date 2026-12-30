#pragma once
#include "CPlayer.hpp"
#include "CTile.hpp"
#include <memory>
#include <vector>
#define CHANCE_CARDS 13
#define COMMUNITY_CARDS 13

enum EPlayerStatus {remaining, eliminated};

class CGameManager {
private:
    std::vector<CPlayer> _players;
    std::vector<std::shared_ptr<CTile>> _board;
    std::vector<int> _player_positions;
    std::vector<EPlayerStatus> _remainingPlayers; 
    int _prison_position;
    int _board_size;
    int _nb_players;
    void payForMaintenance(int player_id, int house_fee, int hotel_fee);
    void movePlayerToRandomAvenue(int player_id);
    void movePlayerBackwards(int player_id, int tiles);
public:
    CGameManager(const std::vector<CPlayer>& players, const std::vector<std::shared_ptr<CTile>>& board, int prison_position);
    void printBoard();
    void eliminatePlayer(int player_id);
    EPlayResult playTurn(int player_id); // Plays player on tile.
    int howManyRemain();
    void printPlayerMoney(int player_id);
    std::array<int, 2> rollDicePlayer(int player_id);
    bool isPlayerInPrison(int player_id);
    void playerSpendTurnInPrison(int player_id);
    void movePlayerToPrison(int player_id);
    void printPlayerTurn(int player_id);
    void updateSpritePlayer(int player_id, EMovementStatus); // Updates tile sprite depending on player_id and status (0 : arriving, 1 : leaving)
    void movePlayerForward(int player_id);
    bool isPlayerEliminated(int player_id);
    void startPrisonTimerPlayer(int player_id);
    void updateMonopolies();
    void checkBankruptcy();
    void listPosessions(int player_id);
    void auctionTilePlayer(int player_id);
    bool hasPlayerMortgages(int player_id);
    void handleMortgages(int player_id);
    void printPlayerMortgages(int player_id);
    void chanceCardForPlayer(int player_id);
    void communityChestForPlayer(int player_id);
    CPlayer returnWinner();
};