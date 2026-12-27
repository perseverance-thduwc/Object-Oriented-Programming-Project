#ifndef ITEMHEADER
#define ITEMHEADER

#include <string>

class Character;

class Item {
protected:
    std::string mName;
    int mValue;

public:
    Item(const std::string& name, int value);
    virtual ~Item();

    const std::string& getName() const;
    int getValue() const;

    virtual void applyItem(Character& user) = 0;
    virtual std::string getItemType() const = 0;
    virtual std::string getDescription() const = 0;
};

class Potion : public Item {
private:
    int mHealAmount;
    int mManaAmount;

public:
    Potion(const std::string& name, int value, int healAmount,
           int manaAmount = 0);
    ~Potion() override;

    int getHealAmount() const;
    int getManaAmount() const;

    void applyItem(Character& user) override;
    std::string getItemType() const override;
    std::string getDescription() const override;
};

#endif
