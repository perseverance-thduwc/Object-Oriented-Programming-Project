#include "HeroesAndBoss.h"
#include <cassert>
#include <iostream>

// ================= PlayerCharacter =================
PlayerCharacter::PlayerCharacter(const std::string& name, int maxHealth,
                                 int maxMana, int attack)
    : Character(name, maxHealth, maxMana, attack) {
    addSkill(new Skill("Shield Bash", 8, 35, Skill::EFFECT_STUN, 2));
    addSkill(new Skill("Deep Breath", 12, 35, Skill::EFFECT_REGEN, 3));
    addSkill(new Skill("Mighty Blow", 16, 50));
}
PlayerCharacter::~PlayerCharacter() {}

int PlayerCharacter::performAction(Character& target) {
    return hitTarget(target, getAttack(), "attacks");
}
void PlayerCharacter::speak() const {
    std::cout << mName << ": Ready for battle." << std::endl;
}

// ================= Enemy =================
Enemy::Enemy(const std::string& name, int maxHealth, int maxMana,
             int attack)
    : Character(name, maxHealth, maxMana, attack) {}
Enemy::~Enemy() {}

int Enemy::performAction(Character& target) {
    return hitTarget(target, getAttack(), "attacks");
}
void Enemy::speak() const {
    std::cout << mName << ": A foe appears." << std::endl;
}

// ================= AmoebaBoss =================
AmoebaBoss::AmoebaBoss(const std::string& name, int maxHealth, int maxMana,
                       int attack)
    : Character(name, maxHealth, maxMana, attack),
      mSpinPower(2), mActions(0) {
    addSkill(new Skill("Toxic Storm", 12, 14, Skill::EFFECT_STUN, 1));
}
AmoebaBoss::~AmoebaBoss() {}

// Chu ky 3 luot: Toxic Storm (choang) -> Pseudopod Slam -> xoay dap
int AmoebaBoss::performAction(Character& target) {
    mActions += 1;
    int step = mActions % 3;

    if (step == 1 && mMana >= mSkills[0]->getMpCost()
        && target.activeEffectCount() == 0) {
        return castSkill(0, target);
    }
    if (step == 2) {
        return hitTarget(target, getAttack() * 3 / 2
                         + mSpinPower, "crushes");
    }
    return hitTarget(target, getAttack() + mSpinPower,
                     "slams");
}
void AmoebaBoss::speak() const {
    std::cout << mName << ": The final battle begins." << std::endl;
}
