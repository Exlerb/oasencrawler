#include <iostream>
#include <cstdlib>
#include <cmath>
#include <vector>
#include "enemy.h"
#include "character.h"
using namespace std;

Enemy::Enemy(int x, int y, int difficulty)
    : x(x), y(y), hp(3 + difficulty), dmg(1 + difficulty), chasing(false) {}

bool Enemy::isTileFree(int tx, int ty, const Character& player, const vector<Enemy>& enemies) const {
    if(tx < 0 || tx >= 5 || ty < 0 || ty >= 5) return false;
    if(tx == player.getX() && ty == player.getY()) return false;
    for(const Enemy& e : enemies) {
        if(&e == this) continue;
        if(e.getX() == tx && e.getY() == ty && e.getHp() > 0) return false;
    }
    return true;
}

bool Enemy::isTileFree(int tx, int ty, const vector<Enemy>& enemies) const {
    if(tx < 0 || tx >= 5 || ty < 0 || ty >= 5) return false;
    for(const Enemy& e : enemies) {
        if(&e == this) continue;
        if(e.getX() == tx && e.getY() == ty && e.getHp() > 0) return false;
    }
    return true;
}

bool Enemy::moveTowards(const Character& player, const vector<Enemy>& enemies) {
    int px = player.getX(), py = player.getY();
    int targets[4][2] = {{x, y-1}, {x, y+1}, {x-1, y}, {x+1, y}};
    int bestIdx = -1, bestDist = 999;

    for(int i = 0; i < 4; i++) {
        int tx = targets[i][0], ty = targets[i][1];
        if(!isTileFree(tx, ty, player, enemies)) continue;
        int dist = abs(tx - px) + abs(ty - py);
        if(dist < bestDist) { bestDist = dist; bestIdx = i; }
    }

    if(bestIdx != -1) { x = targets[bestIdx][0]; y = targets[bestIdx][1]; return true; }
    return false;
}

bool Enemy::moveRandom(const vector<Enemy>& enemies) {
    vector<pair<int,int>> possible;
    int dirs[4][2] = {{x, y-1}, {x, y+1}, {x-1, y}, {x+1, y}};

    for(int i = 0; i < 4; i++) {
        int tx = dirs[i][0], ty = dirs[i][1];
        if(isTileFree(tx, ty, enemies)) possible.push_back({tx, ty});
    }

    if(!possible.empty()) {
        auto [nx, ny] = possible[rand() % possible.size()];
        x = nx; y = ny; return true;
    }
    return false;
}

void Enemy::attack(Character& player) {
    cout << "Enemy attacks! (-" << dmg << " HP)\n";
    player.takeDamage(dmg);
}

void Enemy::takeDamage(int dmg) { hp -= dmg; }