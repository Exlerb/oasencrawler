#include <iostream>
#include <cstdlib>
#include "board.h"
using namespace std;

int Board::difficulty = 1;

Board::Board() {
    generateBoard();
}

void Board::generateBoard() {
    boardRelics = 0;
    bool wellPlaced = false;
    
    for(int y = 0; y < SIZE; y++) {
        for(int x = 0; x < SIZE; x++) {
            int r = rand() % 100;  // 0-99 for percentages

            if(r < 40) grid[x][y] = TileType::EMPTY;      // 40% empty
            else if(r < 70) grid[x][y] = TileType::TRAP;  // 30% traps
            else if(r < 85) {                              // 15% wells (max 1)
                if(!wellPlaced) {
                    grid[x][y] = TileType::WELL;
                    wellPlaced = true;
                } else grid[x][y] = TileType::EMPTY;
            }
            else {                                          // 15% relics
                grid[x][y] = TileType::RELIC;
                boardRelics++;
            }
        }
    }

    if(!wellPlaced) {
        int bx, by;
        do { bx = rand() % SIZE; by = rand() % SIZE; }
        while(grid[bx][by] == TileType::RELIC);
        grid[bx][by] = TileType::WELL;
    }

    if(boardRelics == 0) {
        int rx, ry;
        do { rx = rand() % SIZE; ry = rand() % SIZE; }
        while(grid[rx][ry] == TileType::WELL);
        grid[rx][ry] = TileType::RELIC;
        boardRelics = 1;
    }
    if(boardRelics > 4) boardRelics = 4;  // Balance cap
}

void Board::clearTile(int x, int y) {
    if(grid[x][y] == TileType::RELIC) boardRelics--;
    grid[x][y] = TileType::EMPTY;
}

void Board::reset() { generateBoard(); }

int Board::countRemainingRelics() const {
    int count = 0;
    for(int y = 0; y < SIZE; y++) {
        for(int x = 0; x < SIZE; x++) {
            if(grid[x][y] == TileType::RELIC) count++;
        }
    }
    return count;
}