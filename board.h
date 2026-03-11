#ifndef BOARD_H
#define BOARD_H

enum class TileType {
    EMPTY,
    TRAP,
    WELL,
    RELIC
};

class Board {
public:
    Board();
    static const int SIZE = 5;
    static int difficulty;

    int getBoardRelics() const { return boardRelics; }
    TileType getTile(int x, int y) const { return grid[x][y]; }
    void clearTile(int x, int y);
    void reset();
    int countRemainingRelics() const;

private:
    TileType grid[SIZE][SIZE];
    int boardRelics;
    void generateBoard();
};

#endif