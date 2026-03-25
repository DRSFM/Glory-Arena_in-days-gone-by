# Glory Arena

## 这是什么

`Glory Arena` 是一个手写的 C++ 小型战斗原型项目。

当前核心目标不是做大型游戏框架，而是保持一个清晰、能运行、方便继续扩展的控制台战斗练习项目。

## 当前结构

- [main.cpp](F:/vscode代码/codex代码实验/Glory%20Arena/main.cpp)
  作用：最小运行入口，负责创建角色并触发一段战斗流程。

- [character.h](F:/vscode代码/codex代码实验/Glory%20Arena/character.h)
  作用：声明战斗角色体系，包括 `fighter` 基类与多个派生类。

- [character.cpp](F:/vscode代码/codex代码实验/Glory%20Arena/character.cpp)
  作用：实现构造、攻击、受伤等核心行为。

- [visual_main.cpp](F:/vscode代码/codex代码实验/Glory%20Arena/visual_main.cpp)
  作用：最小 raylib 窗口原型入口，用来展示基础战斗状态面板与日志区域。

- `.vscode/tasks.json`
  作用：提供 VS Code 下的本地构建任务。

## 目前已经具备的能力

- 基础角色类
- 虚函数攻击模型
- 受伤与死亡判定
- 一个最小回合制战斗循环
- 胜负判定与队伍轮流出手
- 第一版职业技能与被动特性
- 现成的可运行示例程序 `.build/GloryArena.exe`
- 一个最小原生 2D 窗口原型 `.build/GloryArenaWindow.exe`
- 窗口版现已支持第一版键盘操作：选技能、选目标、确认行动
- 浏览器版现已可在工作区前端路由 `/glory-arena` 中直接操作，不再必须单独打开原生窗口

## 当前项目状态

这个项目目前处于“原型整理期，但源码已经恢复可编译状态”。

也就是说：

- 核心思路已经成型
- 代码量还很小
- 还没有形成完整的玩法系统
- 当前已经完成了一轮源码修复与 MSVC 编译验证
- 当前已经完成一轮队伍战斗闭环验证
- 当前已经完成第一版 raylib 可交互窗口原型
- 当前已经完成第一版 React 浏览器可操作原型
- 当前浏览器版与窗口版的战斗文案已经重新拉回同一气质
- 当前浏览器版已经进入“最小事件流 + 分步结算”阶段：敌方回合不再一口气瞬结，而是按事件逐步播放
- 当前浏览器版已经加入第一版人物形象占位与轻动画反馈：行动高亮、目标锁定、受击闪烁、治疗提示、日志浮现
- 当前浏览器版已经进入“左英雄、右怪物”的战斗舞台布局，并开始用轻量模型卡面承载角色辨识
- 当前浏览器版已经把最小战斗状态契约独立出来，后续窗口版可以逐步向同一套事件/状态语义靠拢
- 接下来最适合做的是：继续把浏览器版事件流收稳，并逐步把窗口版往同一套更稳定的战斗状态模型上靠，而不是长期双轨各写一套

## 推荐阅读顺序

1. [README.md](F:/vscode代码/codex代码实验/Glory%20Arena/README.md)
2. [AGENTS.md](F:/vscode代码/codex代码实验/Glory%20Arena/AGENTS.md)
3. [project-memory.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/project-memory.md)
4. [handoff.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/handoff.md)
5. [module-map.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/module-map.md)

## 构建说明

当前可以使用 MSVC Build Tools 编译。示例命令如下：

```powershell
cmd /c 'call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul && cd /d "F:\vscode代码\codex代码实验\Glory Arena" && cl /std:c++17 /utf-8 /EHsc /nologo main.cpp character.cpp /Fe:GloryArena.exe'
```

## 下一步建议

1. 继续把浏览器版的最小战斗事件流收成更稳定的共享状态契约
2. 决定第一版人物形象要继续走头像卡面、剪影，还是更明确的小立绘方向
3. 继续保留原生窗口模式作为独立验证入口，但逐步把它向浏览器版的事件流与文案层靠拢，避免长期逻辑漂移
