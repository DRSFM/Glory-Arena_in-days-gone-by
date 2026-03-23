#include <iostream>

#include "character.h"

using namespace std;

fighter::fighter(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp)
    : name(my_name), hp(my_hp), max_hp(my_hp), sex(my_sex), fund_power(my_fund_power), mp(my_mp),
      Multiplier(1.0), final_power(0.0)
{
    cout << "单位：" << name << "已就绪，正在等待战斗开始" << endl;
}

fighter::~fighter()
{
}

bool fighter::spend_mp(double cost)
{
    if (mp < cost) {
        return false;
    }

    mp -= cost;
    return true;
}

void fighter::restore_mp(double amount)
{
    mp += amount;
    cout << name << "恢复了" << static_cast<int>(amount) << "点魔力，目前还有：" << static_cast<int>(mp)
         << "点魔力" << endl;
}

void fighter::heal(double amount)
{
    hp += amount;
    if (hp > max_hp) {
        hp = max_hp;
    }

    cout << name << "回复了" << static_cast<int>(amount) << "点生命，目前还剩：" << static_cast<int>(hp)
         << "点血量" << endl;
}

double fighter::deal_damage(fighter& target, double multiplier)
{
    final_power = multiplier * fund_power;
    return target.takedamage(final_power);
}

void fighter::attack(fighter& target)
{
    deal_damage(target, Multiplier);
}

double fighter::takedamage(double damage)
{
    hp -= damage;
    if (hp < 0) {
        hp = 0;
    }

    cout << name << "被攻击了，损失了" << static_cast<int>(damage) << "点血量，目前还剩："
         << static_cast<int>(hp) << "点血量" << endl;

    if (isdead()) {
        cout << name << "已经倒下了" << endl;
    }

    return damage;
}

void warrior::attack(fighter& target)
{
    if (spend_mp(10.0)) {
        cout << "战士" << name << "深吸一口气，使出了重斩，顺手把地上的碎石都劈飞了" << endl;
        deal_damage(target, 1.8);
        cout << name << "这一招消耗了10点魔力，目前还剩：" << static_cast<int>(mp) << "点魔力" << endl;
        return;
    }

    cout << "战士" << name << "使用了长剑攻击，然后擦了擦剑上的灰尘" << endl;
    fighter::attack(target);
}

double warrior::takedamage(double damage)
{
    double reduced_damage = damage - 2.0;
    if (reduced_damage < 0) {
        reduced_damage = 0;
    }

    cout << "战士" << name << "咬了咬牙，硬是扛掉了2点伤害" << endl;
    return fighter::takedamage(reduced_damage);
}

warrior::warrior(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp)
    : fighter(my_name, my_sex, my_hp, my_fund_power, my_mp)
{
    cout << "名为" << name << "的战士已经准备就绪，但其战斗之前想先睡一觉。" << endl;
}

warrior::~warrior()
{
}

void mage::attack(fighter& target)
{
    cout << "法师" << name << "偷偷从空气里薅回了5点魔力，书页都跟着抖了一下" << endl;
    restore_mp(5.0);

    if (spend_mp(15.0)) {
        cout << "法师" << name << "抬手凝出一颗火球，烫得四周空气都扭曲了一下" << endl;
        deal_damage(target, 2.0);
        cout << name << "施放火球术消耗了15点魔力，目前还剩：" << static_cast<int>(mp)
             << "点魔力" << endl;
        return;
    }

    cout << "法师" << name << "使用了魔杖进行远程攻击，然后看了一下魔导书" << endl;
    fighter::attack(target);
}

mage::mage(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp)
    : fighter(my_name, my_sex, my_hp, my_fund_power, my_mp)
{
    cout << "名为" << name << "的法师已经准备就绪，但其战斗之前想先练习一下传送魔法方便跑路。"
         << endl;
}

mage::~mage()
{
}

void succubus::attack(fighter& target)
{
    if (spend_mp(12.0)) {
        cout << "魅魔姐姐" << name << "轻轻勾了勾手指，使出魅惑汲取，还故意慢悠悠地摇了摇尾巴" << endl;
        double actual_damage = deal_damage(target, 1.4);
        heal(actual_damage * 0.4);
        restore_mp(3.0);
        cout << name << "这一下消耗了12点魔力，但又顺手撩回了3点魔力，目前还剩："
             << static_cast<int>(mp) << "点魔力" << endl;
        return;
    }

    cout << "魅魔姐姐" << name << "使用了天生的魔力进行远程攻击，然后摇了摇性感的尾巴" << endl;
    fighter::attack(target);
    restore_mp(3.0);
}

succubus::succubus(const string& my_name, double my_hp, double my_fund_power, double my_mp)
    : fighter(my_name, Sex::Female, my_hp, my_fund_power, my_mp)
{
    cout << "名为" << name << "的魅魔已经准备就绪，从紫色的迷蒙雾气中伸了个懒腰" << endl;
}

succubus::~succubus()
{
}

void monster::attack(fighter& target)
{
    if (hp <= max_hp * 0.5 && spend_mp(8.0)) {
        cout << "怪物" << name << "被逼急了，龇着牙扑上来狠狠干了一记撕咬" << endl;
        deal_damage(target, 1.6);
        cout << name << "的野性爆发消耗了8点魔力，目前还剩：" << static_cast<int>(mp) << "点魔力" << endl;
        return;
    }

    cout << "怪物" << name << "猛扑上前，用蛮力发起攻击" << endl;
    fighter::attack(target);
}

monster::monster(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp)
    : fighter(my_name, my_sex, my_hp, my_fund_power, my_mp)
{
    cout << "怪物" << name << "已经进入战场，正在环顾四周寻找猎物" << endl;
}

monster::~monster()
{
}

void boss::attack(fighter& target)
{
    if (hp <= max_hp * 0.5 && spend_mp(20.0)) {
        cout << "首领" << name << "抬手撕开一缕黑焰，使出了深渊震击，连空气都像被压弯了一截" << endl;
        deal_damage(target, 2.2);
        cout << name << "施放深渊震击消耗了20点魔力，目前还剩：" << static_cast<int>(mp)
             << "点魔力" << endl;
        return;
    }

    cout << "首领" << name << "爆发出更强的威压，发动了强化攻击" << endl;
    deal_damage(target, 1.5);
}

boss::boss(const string& my_name, Sex my_sex, double my_hp, double my_fund_power, double my_mp)
    : fighter(my_name, my_sex, my_hp, my_fund_power, my_mp)
{
    cout << "首领" << name << "已经登场，战斗气氛瞬间变得危险起来" << endl;
}

boss::~boss()
{
}
