#include "GameSupport.h"
// File: Character.cpp
#include "Character.h"
#include <cassert>
#include <iomanip>
#include <iostream>

int Character::totalCharacters = 0;

Character::Character(const std::string& name, int maxHealth, int maxMana,
                     int attack)
    : mName(name), mMaxHealth(maxHealth), mHealth(maxHealth),
      mMaxMana(maxMana), mMana(maxMana), mAttack(attack),
      mDefending(false)
{
    assert(maxHealth > 0);
    assert(maxMana >= 0);   
    assert(attack >= 0);
    totalCharacters += 1;
}

// Destructor giải phóng các vật phẩm, kỹ năng và hiệu ứng mà Character sở hữu.
Character::~Character() {
    for (Item* item : mInventory) delete item;
    for (StatusEffect* effect : mActiveEffects) delete effect;
    for (Skill* skill : mSkills) delete skill;
    totalCharacters -= 1;
}

// ===== Getter =====
const std::string& Character::getName() const { return mName; }
int Character::getHealth() const { return mHealth; }
int Character::getMaxHealth() const { return mMaxHealth; }
int Character::getMana() const { return mMana; }
int Character::getMaxMana() const { return mMaxMana; }
int Character::getAttack() const { return mAttack; }
bool Character::isAlive() const { return mHealth > 0; }

// ===== Mau & MP =====
void Character::changeHealth(int delta) {
    mHealth += delta;
    if (mHealth < 0) mHealth = 0;
    if (mHealth > getMaxHealth()) mHealth = getMaxHealth();
}

void Character::increaseMaxHealth(int amount) {
    if (amount <= 0) return;
    mMaxHealth += amount;
}

void Character::increaseAttack(int amount) {
    if (amount > 0) mAttack += amount;
}

void Character::restoreFull() {
    mHealth = getMaxHealth();
    mMana = mMaxMana;
}

void Character::changeMana(int delta) {
    mMana += delta;
    if (mMana < 0) mMana = 0;
    if (mMana > mMaxMana) mMana = mMaxMana;
}

// Sát thương bằng rawDamage; Defend giảm sát thương nhận còn khoảng một phần tư.
int Character::takeDamage(int rawDamage) {
    if (rawDamage <= 0) return 0;
    int real = rawDamage;
    if (mDefending) real = (real + 1) / 4;
    mHealth -= real;
    if (mHealth < 0) mHealth = 0;
    return real;
}

// Moi don danh hop le deu gay sat thuong theo cong thuc thong thuong.
int Character::hitTarget(Character& target, int rawDamage,
                         const std::string& action) {
    int real = target.takeDamage(rawDamage);
    std::cout << "  -> " << mName << " " << action << " " << target.getName()
              << ": loses " << real << " HP." << std::endl;
    return real;
}

void Character::defend() {
    mDefending = true;
    changeMana(6);
    std::cout << "  -> [DEFEND] " << mName
              << " braces for impact (damage reduced, +6 MP)." << std::endl;
}
void Character::endDefend() { mDefending = false; }

void Character::heal(int amount) {
    if (amount < 0) throw GameException("Logic error: heal amount cannot be negative!");
    if (!isAlive()) return;   // nguoi da guc khong the hoi mau
    mHealth += amount;
    if (mHealth > getMaxHealth()) mHealth = getMaxHealth();
}

void Character::heal(double ratioOfMax) {
    assert(ratioOfMax > 0.0 && ratioOfMax <= 1.0);
    heal((int)(mMaxHealth * ratioOfMax)); // dung lai nap chong 1
}

// ===== Tui do =====
bool Character::addItem(Item* item) {
    if (item == nullptr || (int)mInventory.size() >= MAX_ITEMS) return false;
    mInventory.push_back(item);
    return true;
}

int Character::itemCount() const { return (int)mInventory.size(); }

Item* Character::itemAt(int index) const {
    assert(index >= 0 && index < itemCount());
    return mInventory[index];
}

void Character::useItem(int index) {
    if (index < 0 || index >= itemCount()) {
        throw GameException(mName + " chose an invalid inventory slot: "
                            + intToString(index));
    }

    Item* chosen = mInventory[index];
    chosen->applyItem(*this);

    delete chosen;
    mInventory.erase(mInventory.begin() + index);
}

void Character::printInventory() const {
    std::cout << "  " << mName << "'s inventory (" << itemCount() << "/"
              << MAX_ITEMS << "):" << std::endl;
    if (mInventory.empty()) {
        std::cout << "    (empty)" << std::endl;
        return;
    }
    for (int i = 0; i < itemCount(); i++) {
        std::cout << "    "
                  << "[" << (i + 1) << "] "
                  << mInventory[i]->getDescription()
                  << std::endl;
    }
}

// ===== Hieu ung trang thai =====
void Character::addStatusEffect(StatusEffect* effect) {
    assert(effect != 0);
    if ((int)mActiveEffects.size() >= MAX_EFFECTS) {   // day -> bo hieu ung cu nhat
        delete mActiveEffects.front();
        mActiveEffects.erase(mActiveEffects.begin());
    }
    mActiveEffects.push_back(effect);
}

bool Character::processTurnEffects() {
    bool canAct = true;
    size_t i = 0;
    while (i < mActiveEffects.size()) {
        StatusEffect* e = mActiveEffects[i];
        if (!e->onTurnStart(*this)) canAct = false;  // Dynamic Binding
        e->decrementTurn();
        if (e->isExpired()) {
            std::cout << "  [END] Effect '" << e->getName() << "' on "
                      << mName << " has expired." << std::endl;
            delete e;
            mActiveEffects.erase(mActiveEffects.begin() + i);
        } else {
            i++;
        }
    }
    return canAct;
}

int Character::activeEffectCount() const { return (int)mActiveEffects.size(); }


// ===== Ky nang =====
bool Character::addSkill(Skill* skill) {
    if (skill == nullptr) return false;
    mSkills.push_back(skill);
    return true;
}

int Character::skillCount() const { return (int)mSkills.size(); }

Skill* Character::skillAt(int index) const {
    assert(index >= 0 && index < skillCount());
    return mSkills[index];
}


int Character::castSkill(int index, Character& target) {
    if (index < 0 || index >= skillCount()) {
        throw GameException(mName + " chose an invalid skill: "
                            + intToString(index));
    }
    return mSkills[index]->cast(*this, target);   // co the throw (het MP)
}

// ===== In trang thai (iomanip) =====
void Character::printStatus() const {
    std::cout << std::left << "  " << std::setw(20) << mName
              << "HP[" << mHealth << "/" << getMaxHealth() << "] MP[" << mMana << "]" << (isAlive() ? "" : "  (DEAD)") << std::endl;
    for (const StatusEffect* e : mActiveEffects) {
        std::cout << "      - " << e->describe() << std::endl;
    }
}

