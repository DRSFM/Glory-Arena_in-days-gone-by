#ifndef CHARACTER_H
#define CHARACTER_H

#include <iostream>
#include <string>

using namespace std;

enum class Sex {
    Female = 0,
    Male = 1
};

class fighter
{
protected:
    string name;
    double hp;
    double max_hp;
    Sex sex;
    double fund_power;
    double mp;
    double Multiplier;
    double final_power;

    bool spend_mp(double cost);
    void restore_mp(double amount);
    void heal(double amount);
    double deal_damage(fighter& target, double multiplier);

public:
    fighter(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp);
    virtual ~fighter();

    virtual void attack(fighter& target);
    virtual double takedamage(double damage);

    double gethp() const { return hp; }
    double getmp() const { return mp; }
    const string& getname() const { return name; }
    bool isdead() const { return hp <= 0; }
};

class warrior : public fighter
{
public:
    warrior(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp);
    ~warrior();
    void attack(fighter& target) override;
    double takedamage(double damage) override;
};

class mage : public fighter
{
public:
    mage(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp);
    ~mage();
    void attack(fighter& target) override;
};

class succubus : public fighter
{
public:
    succubus(const string& my_name, double my_hp, double my_fund_power, double my_mp);
    ~succubus();
    void attack(fighter& target) override;
};

class monster : public fighter
{
public:
    monster(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp);
    ~monster();
    void attack(fighter& target) override;
};

class boss : public fighter
{
public:
    boss(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp);
    ~boss();
    void attack(fighter& target) override;
};

#endif
