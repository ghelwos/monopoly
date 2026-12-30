#pragma once
#include <string>
#include <array>
#include <vector>
#include <memory>
#include <iostream>
#include "CPlayer.hpp"
#define TILE_SPRITE_SIZE 5

enum EMovementStatus {arriving, leaving};
enum EPlayResult {nothing, launch_auction, chance, community_chest};

class CTile {
protected:
    std::string _name;
    int _owner_id = -1; // -1 if no owner
    std::array<std::string, TILE_SPRITE_SIZE> _sprite = {"+---+", "|   |", "|   |", "|   |", "+---+"};
    std::string _colour = "#FFFFFF";
    bool _is_monopoly;

public:
    std::string return_line_from_sprite(int id);
    std::array<int, 3> return_rgb();
    friend std::ostream& operator<<(std::ostream& out, const CTile& tile);
    virtual EPlayResult play(std::vector<CPlayer>& players, int player_id) = 0; // Returns 1 if auction needed, 0 if not.
    void makeMonopoly();
    void makeNotMonopoly();
    void checkMonopoly(const std::vector<std::shared_ptr<CTile>>& same_color_tiles);
    void updateSprite(int player_id, EMovementStatus status);
    virtual void downgrade(CPlayer& player);
    bool isOwner(int player_id);
    virtual void printInfos(); 
    virtual void auction(std::vector<CPlayer>& players);
    virtual bool isMortgaged();
    virtual bool buyBack(CPlayer& player);
    virtual int maintenanceCost(int house_fee, int hotel_fee);
    virtual ~CTile() = default;
};