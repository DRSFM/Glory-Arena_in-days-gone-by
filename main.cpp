#include <iostream>
#include <memory>
#include <vector>

#include "character.h"

using namespace std;

namespace {

bool team_has_survivor(const vector<shared_ptr<fighter>>& team)
{
    for (const auto& member : team) {
        if (!member->isdead()) {
            return true;
        }
    }

    return false;
}

fighter* first_alive_target(vector<shared_ptr<fighter>>& team)
{
    for (auto& member : team) {
        if (!member->isdead()) {
            return member.get();
        }
    }

    return nullptr;
}

void run_team_turn(const string& team_name, vector<shared_ptr<fighter>>& attackers, vector<shared_ptr<fighter>>& defenders)
{
    cout << "\n[" << team_name << "回合]" << endl;

    for (const auto& attacker : attackers) {
        if (attacker->isdead()) {
            continue;
        }

        fighter* target = first_alive_target(defenders);
        if (target == nullptr) {
            return;
        }

        attacker->attack(*target);
    }
}

} // namespace

int main()
{
    shared_ptr<warrior> john = make_shared<warrior>("约翰", Sex::Male, 120.0, 14.0, 25.0);
    shared_ptr<mage> ivy = make_shared<mage>("艾薇", Sex::Female, 90.0, 10.0, 50.0);
    shared_ptr<succubus> camilla = make_shared<succubus>("卡蜜拉", 75.0, 12.0, 60.0);
    shared_ptr<monster> goblin = make_shared<monster>("哥布林", Sex::Male, 85.0, 11.0, 16.0);
    shared_ptr<boss> overlord = make_shared<boss>("深渊领主", Sex::Male, 150.0, 16.0, 80.0);

    vector<shared_ptr<fighter>> heroes = {john, ivy, camilla};
    vector<shared_ptr<fighter>> enemies = {goblin, overlord};

    cout << "\n--- 战斗开始 ---" << endl;

    int round = 1;
    while (team_has_survivor(heroes) && team_has_survivor(enemies)) {
        cout << "\n=== 第" << round << "回合 ===" << endl;
        run_team_turn("英雄队", heroes, enemies);

        if (!team_has_survivor(enemies)) {
            break;
        }

        run_team_turn("敌方", enemies, heroes);
        ++round;
    }

    cout << "\n--- 战斗结束 ---" << endl;
    if (team_has_survivor(heroes)) {
        cout << "英雄队获得了胜利。" << endl;
    } else {
        cout << "敌方赢下了这场战斗。" << endl;
    }

    return 0;
}
