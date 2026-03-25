#ifndef CHARACTER_H
#define CHARACTER_H
#include <vector>

class Enemy;

// Range check for attacks (5x5 diamond, 7x7 with bow)
bool isInRange(int fromX, int fromY, int toX, int toY, bool hasBow = false);

class Character {
private:
    int hp, maxHp, relics, x, y;
    int attack, ranged, armor;
    bool hasSword, hasBow, hasArmor;

public:
    Character(int hp, int relics, int x, int y);

    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getRelics() const { return relics; }
    int getX() const { return x; }
    int getY() const { return y; }
    void inline increaseMaxHp() { maxHp++; hp++; };
    int inline getAttack() const { return attack + (hasSword ? 2 : 0); }
    int inline getRanged() const { return ranged + (hasBow ? 2 : 0); }
    int inline getArmor() const { return armor + (hasArmor ? 2 : 0); }

    void moveUp() { if(y > 0) y--; }
    void moveDown() { if(y < 4) y++; }
    void moveLeft() { if(x > 0) x--; }
    void moveRight() { if(x < 4) x++; }

    void takeDamage(int dmg);
    void heal(int amount = 1) { hp = (hp + amount > maxHp) ? maxHp : hp + amount; }
    void addRelic() { relics++; }

    void findItem(int itemType);
    bool hasItem(int itemType) const;
    void attackEnemy(std::vector<Enemy>& enemies, int range);
};

#endif