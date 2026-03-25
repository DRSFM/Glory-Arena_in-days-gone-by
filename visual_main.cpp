#include <algorithm>
#include <string>
#include <vector>

#include "vendor/raylib/src/raylib.h"

using namespace std;

namespace {

enum class BattlePhase {
    ActionSelect,
    TargetSelect,
    Victory,
    Defeat,
};

struct UnitCard {
    string name;
    string role;
    int hp;
    int max_hp;
    int mp;
    int max_mp;
    bool alive;
};

struct ActionOption {
    string name;
    string description;
    int mpCost;
    int damage;
    bool drains;
};

struct BattleState {
    vector<UnitCard> heroes;
    vector<UnitCard> enemies;
    vector<string> battleLog;
    int roundNumber;
    int activeHeroIndex;
    int selectedActionIndex;
    int selectedTargetIndex;
    BattlePhase phase;
};

float SafeRatio(int current, int maximum)
{
    if (maximum <= 0) {
        return 0.0f;
    }

    return clamp(static_cast<float>(current) / static_cast<float>(maximum), 0.0f, 1.0f);
}

bool TeamHasSurvivor(const vector<UnitCard>& team)
{
    for (const auto& member : team) {
        if (member.alive) {
            return true;
        }
    }

    return false;
}

int FirstAliveIndex(const vector<UnitCard>& team)
{
    for (int index = 0; index < static_cast<int>(team.size()); ++index) {
        if (team[index].alive) {
            return index;
        }
    }

    return -1;
}

int NextAliveIndex(const vector<UnitCard>& team, int currentIndex)
{
    for (int index = currentIndex + 1; index < static_cast<int>(team.size()); ++index) {
        if (team[index].alive) {
            return index;
        }
    }

    return -1;
}

int MoveAliveSelection(const vector<UnitCard>& team, int currentIndex, int direction)
{
    if (team.empty()) {
        return -1;
    }

    int nextIndex = currentIndex;
    for (int guard = 0; guard < static_cast<int>(team.size()); ++guard) {
        nextIndex += direction;
        if (nextIndex < 0) {
            nextIndex = static_cast<int>(team.size()) - 1;
        }
        if (nextIndex >= static_cast<int>(team.size())) {
            nextIndex = 0;
        }
        if (team[nextIndex].alive) {
            return nextIndex;
        }
    }

    return currentIndex;
}

void PushBattleLog(vector<string>& battleLog, const string& line)
{
    battleLog.insert(battleLog.begin(), line);
    if (battleLog.size() > 6) {
        battleLog.pop_back();
    }
}

int ApplyDamage(UnitCard& target, int damage)
{
    const int actualDamage = min(damage, target.hp);
    target.hp -= actualDamage;
    if (target.hp <= 0) {
        target.hp = 0;
        target.alive = false;
    }
    return actualDamage;
}

int ApplyHealing(UnitCard& unit, int amount)
{
    const int recovered = min(amount, unit.max_hp - unit.hp);
    unit.hp += recovered;
    return recovered;
}

vector<ActionOption> GetActionOptions(const UnitCard& hero)
{
    if (hero.role == "warrior") {
        return {
            {"普通攻击", "稳稳推进的一击。", 0, 14, false},
            {"重斩", "双手发力狠狠干下去。", 10, 24, false},
        };
    }

    if (hero.role == "mage") {
        return {
            {"法杖敲击", "用法杖敲出一点疼痛。", 0, 10, false},
            {"火球术", "抬手就把火球糊过去。", 15, 20, false},
        };
    }

    return {
        {"魅惑抓挠", "贴近后顺手挠上一下。", 0, 13, false},
        {"魅惑汲取", "摇着尾巴吸走生命。", 12, 16, true},
    };
}

BattleState CreateBattleState()
{
    BattleState state = {
        {
            {"约翰", "warrior", 120, 120, 25, 25, true},
            {"艾薇", "mage", 90, 90, 50, 50, true},
            {"卡蜜拉", "succubus", 75, 75, 60, 60, true},
        },
        {
            {"哥布林", "monster", 85, 85, 16, 16, true},
            {"深渊领主", "boss", 150, 150, 80, 80, true},
        },
        {},
        1,
        0,
        0,
        0,
        BattlePhase::ActionSelect,
    };

    PushBattleLog(state.battleLog, "方向键选择行动，Enter 确认，Backspace 返回。");
    PushBattleLog(state.battleLog, "第一位行动者已经站稳脚跟，窗口版现在也能直接下指令了。");
    return state;
}

string BuildGlyphSeed(const BattleState& state)
{
    string glyphSeed =
        "Glory Arena - Battle Window Prototype "
        "Glory Arena 战斗窗口原型 "
        "第一版先展示状态、回合信息和日志面板。 "
        "现在可以直接用键盘选技能和目标。 "
        "英雄队 敌方 "
        "当前行动方： 玩家回合 目标选择 胜利 失败 "
        "行动选择 技能选择 攻击目标 战斗日志 当前提示 "
        "生命 魔力 倒下 "
        "普通攻击 重斩 法杖敲击 火球术 魅惑抓挠 魅惑汲取 "
        "方向键选择 Enter确认 Backspace返回 ESC退出窗口 R重新开始 "
        "稳稳推进的一击 双手发力狠狠干下去 用法杖敲出一点疼痛 抬手就把火球糊过去 贴近后顺手挠上一下 摇着尾巴吸走生命 "
        "轮到 行动 请选择攻击目标 魔力不够 技能释放失败 造成 点伤害 恢复 点生命 倒下了 "
        "英雄队获得了胜利 英雄队全员倒下 战斗失败 第 回合开始 敌方开始反击 "
        "第一位行动者已经站稳脚跟 窗口版现在也能直接下指令了 先点技能再点敌人就能把这一轮干脆利落地打出去 "
        "目标已经摆在眼前了 挑一个顺眼的下手吧 场面总算被他们压住了 "
        "敌方那边开始躁动了 反击要来了 怪叫着扑上来挥刀乱砍 龇着牙狠狠干向 "
        "连空气都像被压弯了一截 像是要把 连人带地一起砸穿 "
        "咬紧牙关硬吃下这一击 肩膀一沉 硬是少掉了 点生命 "
        "悄悄捋了捋法袍袖口 又从空气里薅回了 点魔力 甩了甩尾巴 舔着嘴角又回了 点魔力 "
        "火光一炸开就卷出了 点伤害 还不忘嫌弃地撇了撇嘴 "
        "笑得像刚偷到糖 借着那口甜头顺势恢复了 点生命 连脚下碎石都跟着跳了一下 打得干净又扎实 "
        "0123456789/:（）().,-+ ";

    for (const auto& unit : state.heroes) {
        glyphSeed += unit.name + " " + unit.role + " ";
        for (const auto& action : GetActionOptions(unit)) {
            glyphSeed += action.name + " " + action.description + " ";
        }
    }

    for (const auto& unit : state.enemies) {
        glyphSeed += unit.name + " " + unit.role + " ";
    }

    for (const auto& line : state.battleLog) {
        glyphSeed += line + " ";
    }

    return glyphSeed;
}

string CurrentTurnText(const BattleState& state)
{
    if (state.phase == BattlePhase::Victory) {
        return "本场战斗已经结束：英雄队胜利。";
    }

    if (state.phase == BattlePhase::Defeat) {
        return "本场战斗已经结束：英雄队败退。";
    }

    const UnitCard& hero = state.heroes[state.activeHeroIndex];
    if (state.phase == BattlePhase::ActionSelect) {
        return "轮到 " + hero.name + " 选择技能。";
    }

    return "轮到 " + hero.name + " 选择攻击目标。";
}

string CurrentHintText(const BattleState& state)
{
    if (state.phase == BattlePhase::Victory || state.phase == BattlePhase::Defeat) {
        return "按 R 重新开始，或按 ESC 退出窗口。";
    }

    if (state.phase == BattlePhase::TargetSelect) {
        return "左右或上下切目标，Enter 确认，Backspace 返回。";
    }

    return "上下切技能，Enter 进入目标选择。";
}

void StartNextHeroTurn(BattleState& state)
{
    state.selectedActionIndex = 0;
    state.selectedTargetIndex = FirstAliveIndex(state.enemies);
    state.phase = BattlePhase::ActionSelect;

    if (state.activeHeroIndex == 1) {
        state.heroes[state.activeHeroIndex].mp = min(state.heroes[state.activeHeroIndex].max_mp, state.heroes[state.activeHeroIndex].mp + 5);
        PushBattleLog(state.battleLog, state.heroes[state.activeHeroIndex].name + " 悄悄捋了捋法袍袖口，又从空气里薅回了 5 点魔力。");
    }

    if (state.activeHeroIndex == 2) {
        state.heroes[state.activeHeroIndex].mp = min(state.heroes[state.activeHeroIndex].max_mp, state.heroes[state.activeHeroIndex].mp + 3);
        PushBattleLog(state.battleLog, state.heroes[state.activeHeroIndex].name + " 甩了甩尾巴，舔着嘴角又回了 3 点魔力。");
    }

    PushBattleLog(state.battleLog, "轮到 " + state.heroes[state.activeHeroIndex].name + " 出手了，战场空气都跟着绷了一下。");
}

void BeginNewRound(BattleState& state)
{
    state.roundNumber += 1;
    state.activeHeroIndex = FirstAliveIndex(state.heroes);
    PushBattleLog(state.battleLog, "第 " + to_string(state.roundNumber) + " 回合开始，双方都重新绷紧了神经。");
    StartNextHeroTurn(state);
}

void RunEnemyTurn(BattleState& state)
{
    PushBattleLog(state.battleLog, "敌方那边开始躁动了，反击要来了。");

    for (auto& enemy : state.enemies) {
        if (!enemy.alive) {
            continue;
        }

        const int targetIndex = FirstAliveIndex(state.heroes);
        if (targetIndex < 0) {
            state.phase = BattlePhase::Defeat;
            PushBattleLog(state.battleLog, "英雄队全员倒下，战斗失败。");
            return;
        }

        auto& target = state.heroes[targetIndex];
        int damage = 0;
        string attackLine;

        if (enemy.role == "monster" && enemy.hp * 2 <= enemy.max_hp && enemy.mp >= 8) {
            enemy.mp -= 8;
            damage = 16;
            attackLine = enemy.name + " 急红了眼，龇着牙狠狠干向 " + target.name;
        } else if (enemy.role == "boss" && enemy.hp * 2 <= enemy.max_hp && enemy.mp >= 20) {
            enemy.mp -= 20;
            damage = 28;
            attackLine = enemy.name + " 抬手压下一记黑焰震击，连空气都像被压弯了一截，直砸 " + target.name;
        } else if (enemy.role == "boss") {
            damage = 20;
            attackLine = enemy.name + " 沉沉挥出重击，像是要把 " + target.name + " 连人带地一起砸穿";
        } else {
            damage = 11;
            attackLine = enemy.name + " 怪叫着扑上来挥刀乱砍，直奔 " + target.name;
        }

        if (target.role == "warrior") {
            const int reduced = min(2, damage - 1);
            damage -= reduced;
            PushBattleLog(state.battleLog, target.name + " 咬紧牙关硬吃下这一击，肩膀一沉，硬是少掉了 " + to_string(reduced) + " 点生命。");
        }

        const int actualDamage = ApplyDamage(target, damage);
        PushBattleLog(state.battleLog, attackLine + "，造成 " + to_string(actualDamage) + " 点伤害。");

        if (!target.alive) {
            PushBattleLog(state.battleLog, target.name + " 倒下了。");
        }

        if (!TeamHasSurvivor(state.heroes)) {
            state.phase = BattlePhase::Defeat;
            PushBattleLog(state.battleLog, "英雄队全员倒下，战斗失败。");
            return;
        }
    }

    BeginNewRound(state);
}

void ResolveHeroAction(BattleState& state)
{
    auto& hero = state.heroes[state.activeHeroIndex];
    auto actions = GetActionOptions(hero);
    auto& action = actions[state.selectedActionIndex];

    if (hero.mp < action.mpCost) {
        PushBattleLog(state.battleLog, hero.name + " 刚想发力，结果魔力一空，动作硬生生卡住了。");
        state.phase = BattlePhase::ActionSelect;
        return;
    }

    if (state.selectedTargetIndex < 0 || state.selectedTargetIndex >= static_cast<int>(state.enemies.size()) ||
        !state.enemies[state.selectedTargetIndex].alive) {
        state.selectedTargetIndex = FirstAliveIndex(state.enemies);
    }

    auto& target = state.enemies[state.selectedTargetIndex];
    hero.mp -= action.mpCost;
    const int actualDamage = ApplyDamage(target, action.damage);

    if (hero.role == "warrior") {
        if (action.name == "重斩") {
            PushBattleLog(state.battleLog, hero.name + " 双手发力狠狠干下去，把 " + target.name + " 砸得直晃，连脚下碎石都跟着跳了一下，造成 " + to_string(actualDamage) + " 点伤害。");
        } else {
            PushBattleLog(state.battleLog, hero.name + " 稳稳踏前一步，对着 " + target.name + " 来了一记普通攻击，打得干净又扎实，造成 " + to_string(actualDamage) + " 点伤害。");
        }
    } else if (hero.role == "mage") {
        if (action.name == "火球术") {
            PushBattleLog(state.battleLog, hero.name + " 抬手把火球糊向 " + target.name + "，火光一炸开就卷出了 " + to_string(actualDamage) + " 点伤害。");
        } else {
            PushBattleLog(state.battleLog, hero.name + " 拎着法杖敲了 " + target.name + " 一下，还不忘嫌弃地撇了撇嘴，造成 " + to_string(actualDamage) + " 点伤害。");
        }
    } else {
        if (action.name == "魅惑汲取") {
            PushBattleLog(state.battleLog, hero.name + " 摇着尾巴贴了上去，顺手从 " + target.name + " 身上汲走了 " + to_string(actualDamage) + " 点生命，笑得像刚偷到糖。");
        } else {
            PushBattleLog(state.battleLog, hero.name + " 眯着眼从侧面挠了 " + target.name + " 一把，爪尖一挑就带出了 " + to_string(actualDamage) + " 点伤害。");
        }
    }

    if (action.drains && actualDamage > 0) {
        const int recovered = ApplyHealing(hero, max(1, actualDamage * 2 / 5));
        PushBattleLog(state.battleLog, hero.name + " 借着那口甜头顺势恢复了 " + to_string(recovered) + " 点生命。");
    }

    if (!target.alive) {
        PushBattleLog(state.battleLog, target.name + " 倒下了。");
    }

    if (!TeamHasSurvivor(state.enemies)) {
        state.phase = BattlePhase::Victory;
        PushBattleLog(state.battleLog, "英雄队拿下了胜利，场面总算被他们压住了！");
        return;
    }

    const int nextHeroIndex = NextAliveIndex(state.heroes, state.activeHeroIndex);
    if (nextHeroIndex >= 0) {
        state.activeHeroIndex = nextHeroIndex;
        StartNextHeroTurn(state);
        return;
    }

    RunEnemyTurn(state);
}

void HandleInput(BattleState& state)
{
    if (state.phase == BattlePhase::Victory || state.phase == BattlePhase::Defeat) {
        if (IsKeyPressed(KEY_R)) {
            state = CreateBattleState();
        }
        return;
    }

    const UnitCard& activeHero = state.heroes[state.activeHeroIndex];
    const auto actions = GetActionOptions(activeHero);

    if (state.phase == BattlePhase::ActionSelect) {
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            state.selectedActionIndex = (state.selectedActionIndex - 1 + static_cast<int>(actions.size())) % static_cast<int>(actions.size());
        }
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            state.selectedActionIndex = (state.selectedActionIndex + 1) % static_cast<int>(actions.size());
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            state.phase = BattlePhase::TargetSelect;
            state.selectedTargetIndex = FirstAliveIndex(state.enemies);
            PushBattleLog(state.battleLog, "目标已经摆在眼前了，挑一个顺眼的下手吧。");
        }
        return;
    }

    if (IsKeyPressed(KEY_BACKSPACE)) {
        state.phase = BattlePhase::ActionSelect;
        return;
    }

    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        state.selectedTargetIndex = MoveAliveSelection(state.enemies, state.selectedTargetIndex, -1);
    }
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        state.selectedTargetIndex = MoveAliveSelection(state.enemies, state.selectedTargetIndex, 1);
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        ResolveHeroAction(state);
    }
}

void DrawUnitCard(const Font& font, const UnitCard& unit, Rectangle bounds, Color accent, bool focused)
{
    DrawRectangleRounded(bounds, 0.18f, 12, Fade(BLACK, 0.28f));
    DrawRectangleRoundedLinesEx(bounds, 0.18f, 12, focused ? 4.0f : 2.0f, Fade(accent, focused ? 1.0f : 0.9f));

    if (focused) {
        DrawRectangleRounded(bounds, 0.18f, 12, Fade(accent, 0.10f));
    }

    const Color textColor = unit.alive ? RAYWHITE : Fade(LIGHTGRAY, 0.65f);
    const string title = unit.alive ? unit.name : unit.name + " (倒下)";
    const string hpText = "生命 " + to_string(unit.hp) + "/" + to_string(unit.max_hp);
    const string mpText = "魔力 " + to_string(unit.mp) + "/" + to_string(unit.max_mp);

    DrawTextEx(font, title.c_str(), {bounds.x + 18.0f, bounds.y + 18.0f}, 28.0f, 1.0f, textColor);
    DrawTextEx(font, hpText.c_str(), {bounds.x + 18.0f, bounds.y + 64.0f}, 22.0f, 1.0f, textColor);
    DrawTextEx(font, mpText.c_str(), {bounds.x + 18.0f, bounds.y + 98.0f}, 22.0f, 1.0f, textColor);

    Rectangle hpBar = {bounds.x + 18.0f, bounds.y + 138.0f, bounds.width - 36.0f, 14.0f};
    Rectangle mpBar = {bounds.x + 18.0f, bounds.y + 164.0f, bounds.width - 36.0f, 14.0f};

    DrawRectangleRounded(hpBar, 0.45f, 8, Fade(LIGHTGRAY, 0.18f));
    DrawRectangleRounded({hpBar.x, hpBar.y, hpBar.width * SafeRatio(unit.hp, unit.max_hp), hpBar.height}, 0.45f, 8, RED);
    DrawRectangleRounded(mpBar, 0.45f, 8, Fade(LIGHTGRAY, 0.18f));
    DrawRectangleRounded({mpBar.x, mpBar.y, mpBar.width * SafeRatio(unit.mp, unit.max_mp), mpBar.height}, 0.45f, 8, SKYBLUE);
}

void DrawActionPanel(const Font& font, const BattleState& state)
{
    const auto& hero = state.heroes[state.activeHeroIndex];
    const auto actions = GetActionOptions(hero);
    Rectangle panel = {430.0f, 332.0f, 360.0f, 190.0f};

    DrawRectangleRounded(panel, 0.18f, 12, Fade(BLACK, 0.24f));
    DrawRectangleRoundedLinesEx(panel, 0.18f, 12, 2.0f, Fade(Color{180, 126, 255, 255}, 0.85f));
    DrawTextEx(font, state.phase == BattlePhase::TargetSelect ? "攻击目标" : "行动选择", {panel.x + 24.0f, panel.y + 22.0f}, 28.0f, 1.0f, RAYWHITE);

    for (int index = 0; index < static_cast<int>(actions.size()); ++index) {
        Rectangle optionBox = {panel.x + 18.0f, panel.y + 62.0f + index * 52.0f, panel.width - 36.0f, 42.0f};
        const bool selected = state.selectedActionIndex == index;
        const Color borderColor = selected ? Color{255, 214, 102, 255} : Fade(RAYWHITE, 0.18f);
        DrawRectangleRounded(optionBox, 0.24f, 8, selected ? Fade(Color{255, 214, 102, 255}, 0.15f) : Fade(BLACK, 0.18f));
        DrawRectangleRoundedLinesEx(optionBox, 0.24f, 8, 2.0f, borderColor);

        const string title = actions[index].name + "  MP " + to_string(actions[index].mpCost);
        DrawTextEx(font, title.c_str(), {optionBox.x + 14.0f, optionBox.y + 8.0f}, 22.0f, 1.0f, RAYWHITE);
    }

    DrawTextEx(font, actions[state.selectedActionIndex].description.c_str(), {panel.x + 24.0f, panel.y + 172.0f}, 18.0f, 1.0f, Fade(RAYWHITE, 0.72f));
}

void DrawResultOverlay(const Font& font, const BattleState& state)
{
    if (state.phase != BattlePhase::Victory && state.phase != BattlePhase::Defeat) {
        return;
    }

    const char* title = state.phase == BattlePhase::Victory ? "英雄队胜利" : "英雄队败退";
    const char* subtitle = state.phase == BattlePhase::Victory ? "按 R 可以再打一场。" : "按 R 可以重新开战。";

    DrawRectangle(0, 0, 1280, 760, Fade(BLACK, 0.45f));
    Rectangle dialog = {360.0f, 248.0f, 560.0f, 180.0f};
    DrawRectangleRounded(dialog, 0.18f, 12, Color{20, 24, 36, 240});
    DrawRectangleRoundedLinesEx(dialog, 0.18f, 12, 3.0f, state.phase == BattlePhase::Victory ? Color{133, 236, 176, 255} : Color{255, 143, 112, 255});
    DrawTextEx(font, title, {dialog.x + 34.0f, dialog.y + 40.0f}, 40.0f, 1.0f, RAYWHITE);
    DrawTextEx(font, subtitle, {dialog.x + 36.0f, dialog.y + 102.0f}, 24.0f, 1.0f, Fade(RAYWHITE, 0.82f));
}

} // namespace

int main()
{
    const int screenWidth = 1280;
    const int screenHeight = 760;
    const char* fontPath = "assets/fonts/NotoSansCJKsc-Regular.otf";
    const int baseFontSize = 64;

    BattleState state = CreateBattleState();
    const string glyphSeed = BuildGlyphSeed(state);

    InitWindow(screenWidth, screenHeight, "Glory Arena - Battle Window Prototype");
    SetTargetFPS(60);

    int codepointCount = 0;
    int* codepoints = LoadCodepoints(glyphSeed.c_str(), &codepointCount);
    Font uiFont = LoadFontEx(fontPath, baseFontSize, codepoints, codepointCount);
    UnloadCodepoints(codepoints);
    SetTextureFilter(uiFont.texture, TEXTURE_FILTER_BILINEAR);

    while (!WindowShouldClose()) {
        HandleInput(state);

        BeginDrawing();
        ClearBackground(Color{16, 18, 27, 255});

        DrawRectangleGradientV(0, 0, screenWidth, screenHeight, Color{31, 36, 56, 255}, Color{11, 12, 18, 255});
        DrawCircleGradient(1100, 120, 220.0f, Fade(Color{185, 79, 60, 255}, 0.35f), BLANK);
        DrawCircleGradient(170, 680, 260.0f, Fade(Color{52, 132, 196, 255}, 0.28f), BLANK);

        DrawTextEx(uiFont, "Glory Arena 战斗窗口原型", {48.0f, 34.0f}, 42.0f, 1.0f, RAYWHITE);
        DrawTextEx(uiFont, "现在可以直接用键盘选技能和目标。", {52.0f, 86.0f}, 24.0f, 1.0f, Fade(RAYWHITE, 0.8f));

        DrawTextEx(uiFont, "英雄队", {54.0f, 140.0f}, 30.0f, 1.0f, Color{255, 214, 102, 255});
        DrawTextEx(uiFont, "敌方", {840.0f, 140.0f}, 30.0f, 1.0f, Color{255, 143, 112, 255});

        for (int index = 0; index < static_cast<int>(state.heroes.size()); ++index) {
            Rectangle box = {48.0f, 182.0f + index * 178.0f, 340.0f, 162.0f};
            const bool focused = state.phase != BattlePhase::Victory && state.phase != BattlePhase::Defeat && index == state.activeHeroIndex;
            DrawUnitCard(uiFont, state.heroes[index], box, Color{255, 214, 102, 255}, focused);
        }

        for (int index = 0; index < static_cast<int>(state.enemies.size()); ++index) {
            Rectangle box = {836.0f, 182.0f + index * 178.0f, 396.0f, 162.0f};
            const bool focused = state.phase == BattlePhase::TargetSelect && index == state.selectedTargetIndex;
            DrawUnitCard(uiFont, state.enemies[index], box, Color{255, 143, 112, 255}, focused);
        }

        Rectangle roundPanel = {430.0f, 180.0f, 360.0f, 132.0f};
        DrawRectangleRounded(roundPanel, 0.18f, 12, Fade(BLACK, 0.26f));
        DrawRectangleRoundedLinesEx(roundPanel, 0.18f, 12, 2.0f, Fade(Color{126, 195, 255, 255}, 0.9f));
        DrawTextEx(uiFont, ("第 " + to_string(state.roundNumber) + " 回合").c_str(), {roundPanel.x + 26.0f, roundPanel.y + 26.0f}, 32.0f, 1.0f, RAYWHITE);
        DrawTextEx(uiFont, CurrentTurnText(state).c_str(), {roundPanel.x + 26.0f, roundPanel.y + 74.0f}, 22.0f, 1.0f, Fade(RAYWHITE, 0.85f));

        DrawActionPanel(uiFont, state);

        Rectangle logPanel = {430.0f, 540.0f, 802.0f, 160.0f};
        DrawRectangleRounded(logPanel, 0.18f, 12, Fade(BLACK, 0.28f));
        DrawRectangleRoundedLinesEx(logPanel, 0.18f, 12, 2.0f, Fade(Color{133, 236, 176, 255}, 0.85f));
        DrawTextEx(uiFont, "战斗日志", {logPanel.x + 24.0f, logPanel.y + 18.0f}, 28.0f, 1.0f, RAYWHITE);

        for (int index = 0; index < static_cast<int>(state.battleLog.size()); ++index) {
            DrawTextEx(uiFont, state.battleLog[index].c_str(), {logPanel.x + 26.0f, logPanel.y + 56.0f + index * 24.0f}, 20.0f, 1.0f, Fade(RAYWHITE, 0.85f));
        }

        DrawTextEx(uiFont, CurrentHintText(state).c_str(), {50.0f, 716.0f}, 20.0f, 1.0f, Fade(RAYWHITE, 0.68f));
        DrawResultOverlay(uiFont, state);

        EndDrawing();
    }

    UnloadFont(uiFont);
    CloseWindow();
    return 0;
}
