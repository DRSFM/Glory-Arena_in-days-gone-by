#include <string>
#include <vector>

#include "vendor/raylib/src/raylib.h"

using namespace std;

namespace {

struct UnitCard {
    string name;
    int hp;
    int max_hp;
    int mp;
    int max_mp;
    bool alive;
};

void DrawUnitCard(const Font& font, const UnitCard& unit, Rectangle bounds, Color accent)
{
    DrawRectangleRounded(bounds, 0.18f, 12, Fade(BLACK, 0.28f));
    DrawRectangleRoundedLinesEx(bounds, 0.18f, 12, 2.0f, Fade(accent, 0.9f));

    const Color textColor = unit.alive ? RAYWHITE : Fade(LIGHTGRAY, 0.65f);
    const string title = unit.alive ? unit.name : unit.name + " (倒下)";
    const string hpText = "生命 " + to_string(unit.hp) + "/" + to_string(unit.max_hp);
    const string mpText = "魔力 " + to_string(unit.mp) + "/" + to_string(unit.max_mp);

    DrawTextEx(font, title.c_str(), {bounds.x + 18.0f, bounds.y + 18.0f}, 28.0f, 1.0f, textColor);
    DrawTextEx(font, hpText.c_str(), {bounds.x + 18.0f, bounds.y + 64.0f}, 22.0f, 1.0f, textColor);
    DrawTextEx(font, mpText.c_str(), {bounds.x + 18.0f, bounds.y + 98.0f}, 22.0f, 1.0f, textColor);

    const float hpRatio = static_cast<float>(unit.hp) / static_cast<float>(unit.max_hp);
    const float mpRatio = static_cast<float>(unit.mp) / static_cast<float>(unit.max_mp);
    Rectangle hpBar = {bounds.x + 18.0f, bounds.y + 138.0f, bounds.width - 36.0f, 14.0f};
    Rectangle mpBar = {bounds.x + 18.0f, bounds.y + 164.0f, bounds.width - 36.0f, 14.0f};

    DrawRectangleRounded(hpBar, 0.45f, 8, Fade(LIGHTGRAY, 0.18f));
    DrawRectangleRounded({hpBar.x, hpBar.y, hpBar.width * hpRatio, hpBar.height}, 0.45f, 8, RED);
    DrawRectangleRounded(mpBar, 0.45f, 8, Fade(LIGHTGRAY, 0.18f));
    DrawRectangleRounded({mpBar.x, mpBar.y, mpBar.width * mpRatio, mpBar.height}, 0.45f, 8, SKYBLUE);
}

} // namespace

int main()
{
    const int screenWidth = 1280;
    const int screenHeight = 760;
    const char* fontPath = "assets/fonts/NotoSansCJKsc-Regular.otf";
    const char* fontSeed =
        "Glory Arena 战斗窗口 英雄队 敌方 回合 生命 魔力 倒下 约翰 艾薇 卡蜜拉 哥布林 深渊领主 "
        "重斩 火球术 魅惑汲取 深渊震击 日志区域 第一版可视化预览";

    InitWindow(screenWidth, screenHeight, "Glory Arena - Battle Window Prototype");
    SetTargetFPS(60);

    int codepointCount = 0;
    int* codepoints = LoadCodepoints(fontSeed, &codepointCount);
    Font uiFont = LoadFontEx(fontPath, 32, codepoints, codepointCount);
    UnloadCodepoints(codepoints);

    vector<UnitCard> heroes = {
        {"约翰", 120, 120, 25, 25, true},
        {"艾薇", 90, 90, 50, 50, true},
        {"卡蜜拉", 75, 75, 60, 60, true},
    };

    vector<UnitCard> enemies = {
        {"哥布林", 85, 85, 16, 16, true},
        {"深渊领主", 150, 150, 80, 80, true},
    };

    vector<string> battleLog = {
        "第一个窗口原型已经打开。",
        "这一版先验证中文字体、状态面板和日志区。",
        "下一步会把真实战斗状态和技能选择接进来。",
    };

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{16, 18, 27, 255});

        DrawRectangleGradientV(0, 0, screenWidth, screenHeight, Color{31, 36, 56, 255}, Color{11, 12, 18, 255});
        DrawCircleGradient(1100, 120, 220.0f, Fade(Color{185, 79, 60, 255}, 0.35f), BLANK);
        DrawCircleGradient(170, 680, 260.0f, Fade(Color{52, 132, 196, 255}, 0.28f), BLANK);

        DrawTextEx(uiFont, "Glory Arena 战斗窗口原型", {48.0f, 34.0f}, 42.0f, 1.0f, RAYWHITE);
        DrawTextEx(uiFont, "第一版先展示状态、回合信息和日志面板。", {52.0f, 86.0f}, 24.0f, 1.0f, Fade(RAYWHITE, 0.8f));

        DrawTextEx(uiFont, "英雄队", {54.0f, 140.0f}, 30.0f, 1.0f, Color{255, 214, 102, 255});
        DrawTextEx(uiFont, "敌方", {840.0f, 140.0f}, 30.0f, 1.0f, Color{255, 143, 112, 255});

        for (int index = 0; index < static_cast<int>(heroes.size()); ++index) {
            Rectangle box = {48.0f, 182.0f + index * 178.0f, 340.0f, 162.0f};
            DrawUnitCard(uiFont, heroes[index], box, Color{255, 214, 102, 255});
        }

        for (int index = 0; index < static_cast<int>(enemies.size()); ++index) {
            Rectangle box = {836.0f, 182.0f + index * 178.0f, 396.0f, 162.0f};
            DrawUnitCard(uiFont, enemies[index], box, Color{255, 143, 112, 255});
        }

        Rectangle roundPanel = {430.0f, 180.0f, 360.0f, 132.0f};
        DrawRectangleRounded(roundPanel, 0.18f, 12, Fade(BLACK, 0.26f));
        DrawRectangleRoundedLinesEx(roundPanel, 0.18f, 12, 2.0f, Fade(Color{126, 195, 255, 255}, 0.9f));
        DrawTextEx(uiFont, "第 1 回合", {roundPanel.x + 26.0f, roundPanel.y + 26.0f}, 32.0f, 1.0f, RAYWHITE);
        DrawTextEx(uiFont, "当前行动方：英雄队", {roundPanel.x + 26.0f, roundPanel.y + 74.0f}, 24.0f, 1.0f, Fade(RAYWHITE, 0.85f));

        Rectangle hintPanel = {430.0f, 332.0f, 360.0f, 150.0f};
        DrawRectangleRounded(hintPanel, 0.18f, 12, Fade(BLACK, 0.24f));
        DrawRectangleRoundedLinesEx(hintPanel, 0.18f, 12, 2.0f, Fade(Color{180, 126, 255, 255}, 0.85f));
        DrawTextEx(uiFont, "技能区（预留）", {hintPanel.x + 24.0f, hintPanel.y + 22.0f}, 28.0f, 1.0f, RAYWHITE);
        DrawTextEx(uiFont, "普通攻击 / 职业技能", {hintPanel.x + 24.0f, hintPanel.y + 70.0f}, 23.0f, 1.0f, Fade(RAYWHITE, 0.84f));
        DrawTextEx(uiFont, "后续会接入手动选择。", {hintPanel.x + 24.0f, hintPanel.y + 106.0f}, 22.0f, 1.0f, Fade(RAYWHITE, 0.68f));

        Rectangle logPanel = {430.0f, 504.0f, 802.0f, 196.0f};
        DrawRectangleRounded(logPanel, 0.18f, 12, Fade(BLACK, 0.28f));
        DrawRectangleRoundedLinesEx(logPanel, 0.18f, 12, 2.0f, Fade(Color{133, 236, 176, 255}, 0.85f));
        DrawTextEx(uiFont, "战斗日志", {logPanel.x + 24.0f, logPanel.y + 18.0f}, 28.0f, 1.0f, RAYWHITE);

        for (int index = 0; index < static_cast<int>(battleLog.size()); ++index) {
            DrawTextEx(uiFont, battleLog[index].c_str(), {logPanel.x + 26.0f, logPanel.y + 64.0f + index * 34.0f}, 22.0f, 1.0f, Fade(RAYWHITE, 0.85f));
        }

        DrawTextEx(uiFont, "ESC 退出窗口", {50.0f, 716.0f}, 20.0f, 1.0f, Fade(RAYWHITE, 0.6f));

        EndDrawing();
    }

    UnloadFont(uiFont);
    CloseWindow();
    return 0;
}
