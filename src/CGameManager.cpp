#include "CGameManager.hpp"
#include <iostream>
#define TILE_SPRITE_SIZE 5

CGameManager::CGameManager(const std::vector<CPlayer>& players, const std::vector<std::shared_ptr<CTile>>& board) {  
    _players = players;
    _board = board;
}

void CGameManager::printBoard() {
    // First line
    int n = _board.size();
    int top_left = n / 2;
    int bottom_left = n / 4;
    int top_right = 3 * n / 4 + 1;

    for (int i = 0 ; i < TILE_SPRITE_SIZE ; i++) {
        for (int j = top_left ; j < top_right; j++) {
            std::cout << _board[j]->return_line_from_sprite(i);
        }
        std::cout << std::endl;
    }

    // Second to second to last lines

    int left_value = top_left - 1;
    int right_value = top_right;

    int space_number = (n / 4 - 1) * TILE_SPRITE_SIZE;
    while (left_value > bottom_left) {
        for (int i = 0 ; i < TILE_SPRITE_SIZE ; i++) {
            std::cout << _board[left_value]->return_line_from_sprite(i);
            for (int j = 0 ; j < space_number ; j++) {
                std::cout << " ";
            }
            std::cout << _board[right_value]->return_line_from_sprite(i);
            std::cout << std::endl;
        }
        left_value--;
        right_value++;
    }

    // Last line
    
    for (int i = 0 ; i < TILE_SPRITE_SIZE ; i++) {
        for (int j = bottom_left ; j >= 0; j--) {
            std::cout << _board[j]->return_line_from_sprite(i);
        }
        std::cout << std::endl;
    }
}