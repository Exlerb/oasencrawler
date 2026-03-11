#ifndef ENEMY_H
#define ENEMY_H
#include <vector>
#include "board.h"

class Character;

class Enemy {
private:
    int x, y, hp, dmg;
    bool chasing;  // Once player spotted, chase forever

    bool isTileFree(int tx, int ty, const Character& player, const std::vector<Enemy>& enemies) const;
    bool isTileFree(int tx, int ty, const std::vector<Enemy>& enemies) const;

public:
    Enemy(int x, int y, int difficulty);

    int getX() const { return x; }
    int getY() const { return y; }
    int getHp() const { return hp; }
    bool isChasing() const { return chasing; }
    void startChasing() { chasing = true; }

    bool moveTowards(const Character& player, const std::vector<Enemy>& enemies);
    bool moveRandom(const std::vector<Enemy>& enemies);
    void takeDamage(int dmg);
    void attack(Character& player);
};

#endif