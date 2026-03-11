#include <iostream>
#include <cmath>
#include "character.h"
#include "enemy.h"
using namespace std;

Character::Character(int hp, int relics, int x, int y)
    : hp(hp), maxHp(hp), relics(relics), x(x), y(y) {
    attack = 2; ranged = 1; armor = 1;
    hasSword = hasBow = hasArmor = false;
}

void Character::takeDamage(int dmg) {
    int reduced = dmg - getArmor();
    if(reduced < 1) reduced = 1;
    hp -= reduced;
    cout << " You take " << reduced << " damage (armor blocked " << getArmor() << ")\n";
}

void Character::findItem(int itemType) {
    switch(itemType) {
        case 0: if(!hasSword) { hasSword = true; cout << "Sword found! +2 attack\n"; }
                else cout << "Already have sword\n"; break;
        case 1: if(!hasBow) { hasBow = true; cout << "Bow found! +2 ranged\n"; }
                else cout << "Already have bow\n"; break;
        case 2: if(!hasArmor) { hasArmor = true; cout << "Armor found! +2 armor\n"; }
                else cout << "Already have armor\n"; break;
    }
}

bool Character::hasItem(int itemType) const {
    switch(itemType) {
        case 0: return hasSword;
        case 1: return hasBow;
        case 2: return hasArmor;
        default: return false;
    }
}

void Character::attackEnemy(vector<Enemy>& enemies, int rangeType) {
    bool attacked = false;
    bool isRanged = (rangeType == 2);

    for(Enemy& e : enemies) {
        if(e.getHp() <= 0) continue;

        bool inRange = isRanged ? isInRange(x, y, e.getX(), e.getY(), hasBow)
                                : (abs(e.getX() - x) + abs(e.getY() - y) == 1);

        if(inRange) {
            int dmg = isRanged ? getRanged() : getAttack();
            cout << (isRanged ? "Ranged! " : "Melee! ") << dmg << " damage\n";
            e.takeDamage(dmg);
            attacked = true;
            break;  // One attack per turn
        }
    }
    if(!attacked) cout << "No target in range.\n";
}