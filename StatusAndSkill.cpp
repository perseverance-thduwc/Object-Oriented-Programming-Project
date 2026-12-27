#include "GameSupport.h"
#include "StatusAndSkill.h"
#include "Character.h"
#include <cassert>
#include <iostream>

// ===== StatusEffect =====
StatusEffect::StatusEffect(const std::string& name, int duration)
    : mName(name), mDuration(duration) {
    assert(duration >= 1); // Precondition
}
StatusEffect::~StatusEffect() {}
const std::string& StatusEffect::getName() const { return mName; }
int StatusEffect::getDuration() const { return mDuration; }
bool StatusEffect::isExpired() const { return mDuration <= 0; }
void StatusEffect::decrementTurn() { if (mDuration > 0) mDuration -= 1; }

// ===== StunEffect =====
StunEffect::StunEffect(const std::string& name, int duration)
    : StatusEffect(name, duration) {}
StunEffect::~StunEffect() {}
bool StunEffect::onTurnStart(Character& target) {
    std::cout << "  [STUN] " << target.getName()
              << " is stunned and loses the turn!" << std::endl;
    return false;
}
std::string StunEffect::describe() const {
    return "STUN '" + mName + "': skips turn, "
           + intToString(mDuration) + " turns left";
}

// ===== RegenEffect =====
RegenEffect::RegenEffect(const std::string& name, int duration,
                         int healPerTurn)
    : StatusEffect(name, duration), mHealPerTurn(healPerTurn) {
    assert(healPerTurn > 0);
}
RegenEffect::~RegenEffect() {}
bool RegenEffect::onTurnStart(Character& target) {
    target.heal(mHealPerTurn);
    std::cout << "  [REGEN] " << target.getName() << " recovers "
              << mHealPerTurn << " HP." << std::endl;
    return true;
}
std::string RegenEffect::describe() const {
    return "REGEN '" + mName + "': +" + intToString(mHealPerTurn)
           + " HP/turn, " + intToString(mDuration) + " turns left";
}

// ===== Skill =====
Skill::Skill(const std::string& skillName, int mpCost, int power,
             int effectType, int effectDuration)
    : mSkillName(skillName), mMpCost(mpCost), mPower(power),
      mEffectType(effectType), mEffectDuration(effectDuration) {
    assert(mpCost >= 0);
    assert(power > 0);
    assert(effectType >= EFFECT_NONE && effectType <= EFFECT_REGEN);
    assert(effectDuration >= 1);
}
const std::string& Skill::getSkillName() const { return mSkillName; }
int Skill::getMpCost() const { return mMpCost; }
int Skill::getPower() const { return mPower; }
int Skill::getEffectType() const { return mEffectType; }
int Skill::getEffectDuration() const { return mEffectDuration; }

std::string Skill::getDescription() const {
    std::string s = mSkillName + " (MP " + intToString(mMpCost) + ", power "
                    + intToString(mPower);
    switch (mEffectType) {
    case EFFECT_STUN:  s += ", stun"; break;
    case EFFECT_REGEN: s += ", regen"; break;
    default: break;
    }
    return s + ")";
}

StatusEffect* Skill::createEffect() const {
    int perTurn = mPower / 2;
    if (perTurn < 1) perTurn = 1;
    switch (mEffectType) {
    case EFFECT_STUN:
        return new StunEffect(mSkillName + " (Stun)", mEffectDuration);
    case EFFECT_REGEN:
        return new RegenEffect(mSkillName + " (Regen)", mEffectDuration,
                               perTurn);
    default:
        return 0;
    }
}

int Skill::cast(Character& caster, Character& target) const {
    if (caster.getMana() < mMpCost) {
        throw GameException(caster.getName() + " does not have enough MP for '"
                            + mSkillName + "' (needs " + intToString(mMpCost)
                            + ", has " + intToString(caster.getMana()) + ").");
    }
    caster.changeMana(-mMpCost);

    std::cout << "  -> [SKILL] " << caster.getName() << " uses '" << mSkillName
              << "' (-" << mMpCost << " MP)." << std::endl;
    int real = caster.hitTarget(target, mPower, "strikes");

    StatusEffect* effect = createEffect();
    if (effect != 0) {
        // Regen la hieu ung co loi -> gan len nguoi thi; Stun gan len muc tieu
        Character& owner = (mEffectType == EFFECT_REGEN) ? caster : target;
        std::cout << "     [EFFECT] " << owner.getName() << ": "
                  << effect->describe() << std::endl;
        owner.addStatusEffect(effect);
    }
    return real;
}
