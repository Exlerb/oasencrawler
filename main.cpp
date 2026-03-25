#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>
#include "board.h"
#include "character.h"
#include "enemy.h"
using namespace std;

void printBoard(const Board& board, const Character& player, const vector<Enemy>& enemies) {
    cout << "\n    0 1 2 3 4\n   -----------\n";
    for(int y = 0; y < 5; y++) {
        cout << y << " | ";
        for(int x = 0; x < 5; x++) {
            if(x == player.getX() && y == player.getY()) { cout << "P "; continue; }
            bool enemyHere = false;
            for(const Enemy& e : enemies)
                if(e.getX() == x && e.getY() == y && e.getHp() > 0) { cout << "E "; enemyHere = true; break; }
            if(enemyHere) continue;
            switch(board.getTile(x, y)) {
                case TileType::EMPTY: cout << ". "; break;
                case TileType::TRAP:  cout << "# "; break;
                case TileType::WELL:  cout << "° "; break;
                case TileType::RELIC: cout << "R "; break;
            }
        }
        cout << "\n";
    }
}

void showStatus(const Character& player, const vector<Enemy>& enemies) {
    cout << "\n Difficulty: " << Board::difficulty;
    cout << "\n HP: " << player.getHp() << "/" << player.getMaxHp();
    cout << "\n Relics: " << player.getRelics();
    cout << "\n Attack: " << player.getAttack() << " | Ranged: " << player.getRanged() << " | Armor: " << player.getArmor();
    cout << "\n Items: ";
    if(player.hasItem(0)) cout << "S "; if(player.hasItem(1)) cout << "B "; if(player.hasItem(2)) cout << "R ";
    cout << "\n Enemies: " << enemies.size() << "\n";
}

void processWell(Character& player, Board& board) {
    int r = rand() % (4 + board.difficulty);
    if(r < 2) { player.heal(1); player.findItem(r); cout << "+1 HP\n"; }
    else if(r < (3 + board.difficulty)) { player.heal(2); cout << "Well heals 2 HP!\n"; }
    else {player.increaseMaxHp(); cout << "Well grants +1 max HP!\n"; }
}

bool isInRange(int fromX, int fromY, int toX, int toY, bool hasBow) {
    int dx = toX - fromX, dy = toY - fromY;
    if(!hasBow) {
        const int range[5][5] = 
        {
        {0,0,1,0,0},
        {0,1,1,1,0},
        {1,1,1,1,1},
        {0,1,1,1,0},
        {0,0,1,0,0}}
        ;
        int idx = dx+2, idy = dy+2;
        if(idx<0||idx>4||idy<0||idy>4) return false;
        return range[idx][idy] == 1;
    } else {
        const int rangeBow[7][7] = {
            {0,0,0,1,0,0,0},{0,0,1,1,1,0,0},{0,1,1,1,1,1,0},
            {1,1,1,1,1,1,1},{0,1,1,1,1,1,0},{0,0,1,1,1,0,0},{0,0,0,1,0,0,0}};
        int idx = dx+3, idy = dy+3;
        if(idx<0||idx>6||idy<0||idy>6) return false;
        return rangeBow[idx][idy] == 1;
    }
}

bool isPlayerDetected(const Enemy& enemy, const Character& player) {
    return isInRange(enemy.getX(), enemy.getY(), player.getX(), player.getY(), false);
}

void processEnemies(vector<Enemy>& enemies, Character& player) {
    for(Enemy& e : enemies) {
        if(e.getHp() <= 0) continue;
        bool seesNow = isPlayerDetected(e, player);
        if(seesNow && !e.isChasing()) { e.startChasing(); cout << "!!! ENEMY SPOTTED YOU !!!\n"; }

        if(e.isChasing()) {
            int dist = abs(e.getX() - player.getX()) + abs(e.getY() - player.getY());
            if(dist == 1) e.attack(player);
            else if(e.moveTowards(player, enemies)) cout << "Enemy chasing...\n";
        } else e.moveRandom(enemies);
    }
}

void spawnEnemies(vector<Enemy>& enemies, const Character& player) {
    enemies.clear();
    int count = 1 + (rand() % (1 + Board::difficulty/2));
    if(count > 4) count = 4;
    for(int i = 0; i < count; i++) {
        int ex, ey;
        do { ex = rand() % 5; ey = rand() % 5; } while(ex == player.getX() && ey == player.getY());
        enemies.push_back(Enemy(ex, ey, Board::difficulty));
    }
    cout << count << " enemies appear!\n";
}

int main() {
    srand(time(0));
    cout << " OASENCRAWLER \nControls: w/a/s/d=move, n=melee, f=ranged, i=status, q=quit\n\n";

    Character player(5, 0, 0, 0);
    Board board;
    vector<Enemy> enemies;
    spawnEnemies(enemies, player);

    bool running = true;
    while(running) {
        printBoard(board, player, enemies);
        cout << "> "; char cmd; cin >> cmd;

        switch(cmd) {
            case 'w': case 's': case 'a': case 'd': {
                int oldX = player.getX(), oldY = player.getY();
                switch(cmd) { case 'w': player.moveUp(); break; case 's': player.moveDown(); break;
                              case 'a': player.moveLeft(); break; case 'd': player.moveRight(); break; }

                Enemy* enemyThere = nullptr;
                for(Enemy& e : enemies)
                    if(e.getX() == player.getX() && e.getY() == player.getY() && e.getHp() > 0)
                        { enemyThere = &e; break; }

                if(enemyThere) {
                    cout << "Enemy encounter!\n";
                    int dmg = player.getAttack();
                    cout << "Your attack: " << dmg << " damage\n";
                    enemyThere->takeDamage(dmg);
                    if(enemyThere->getHp() > 0) { cout << "Enemy counters!\n"; enemyThere->attack(player); }
                    else cout << "Enemy defeated!\n";
                    switch(cmd) { case 'w': player.moveDown(); break; case 's': player.moveUp(); break;
                                  case 'a': player.moveRight(); break; case 'd': player.moveLeft(); break; }
                } else {
                    TileType tile = board.getTile(player.getX(), player.getY());
                    switch(tile) {
                        case TileType::TRAP:
                            if(rand() % 6 == 0) { player.takeDamage(2); cout << "Trap! -2 HP\n"; }
                            else cout << "Trap triggers...\n";
                            board.clearTile(player.getX(), player.getY()); break;
                        case TileType::WELL: processWell(player, board); board.clearTile(player.getX(), player.getY()); break;
                        case TileType::RELIC: player.addRelic(); cout << "Relic found!\n"; board.clearTile(player.getX(), player.getY()); break;
                        default: break;
                    }
                }
                break;
            }
            case 'n': player.attackEnemy(enemies, 1); break;
            case 'f': player.attackEnemy(enemies, 2); break;
            case 'i': showStatus(player, enemies); continue;
            case 'q': running = false; continue;
            default: cout << "?\n"; continue;
        }

        processEnemies(enemies, player);
        enemies.erase(remove_if(enemies.begin(), enemies.end(),
            [](const Enemy& e) { return e.getHp() <= 0; }), enemies.end());

        if(board.countRemainingRelics() == 0) {
            cout << "\n=== NEW ROUND - Difficulty increases ===\n";
            Board::difficulty++;
            board.reset();
            spawnEnemies(enemies, player);
        }

        if(player.getHp() <= 0) { cout << "\nGAME OVER! " << player.getRelics() << " relics.\n"; running = false; }
    }
    return 0;
}