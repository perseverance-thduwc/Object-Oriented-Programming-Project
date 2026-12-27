#ifndef HEROESANDBOSSHEADER
#define HEROESANDBOSSHEADER

#include "Character.h"

// Nhan vat duy nhat do nguoi choi dieu khien.
// Ky nang: Shield Bash, Deep Breath, Mighty Blow.
class PlayerCharacter : public Character {
public:
    PlayerCharacter(const std::string& name, int maxHealth, int maxMana,
                    int attack);
    ~PlayerCharacter() override;
    int performAction(Character& target) override;
    void speak() const override;
};

// Quai thong thuong: chi co don tan cong co ban, khong co ky nang rieng.
class Enemy : public Character {
public:
    Enemy(const std::string& name, int maxHealth, int maxMana,
          int attack);
    ~Enemy() override;
    int performAction(Character& target) override;
    void speak() const override;
};

// Boss man 5. Chu ky hanh dong: Toxic Storm (choang) -> Pseudopod Slam -> xoay dap.
class AmoebaBoss : public Character {
private:
    int mSpinPower;
    int mActions;
public:
    AmoebaBoss(const std::string& name, int maxHealth, int maxMana,
               int attack);
    ~AmoebaBoss() override;
    int performAction(Character& target) override;
    void speak() const override;
};

#endif
