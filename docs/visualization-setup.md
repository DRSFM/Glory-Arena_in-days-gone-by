# Visualization Setup Decision

## Purpose

这份文档负责把 `Glory Arena` 可视化阶段的“实现前准备”固定下来，避免后续每次进入图形化工作时重新讨论依赖、字体和目录放置方式。

## Dependency Strategy

### Chosen Approach

可视化阶段采用“项目内本地 vendored dependency”方式接入 `raylib`。

也就是：

1. 不依赖全局安装好的 raylib
2. 不把第一版实现绑死在某个用户本机环境
3. 后续把 raylib 相关头文件和库文件放在项目自己的 `vendor/` 目录下

### Why This Approach

当前项目已经有一套明确的本地 MSVC batch build 流程：

- `.vscode/build-msvc.cmd`

对这个项目来说，最稳的方案不是再引入新的全局工具链前提，而是让图形依赖也能被当前项目本地 build 脚本直接引用。

这样做的优点：

1. 更适合 handoff
2. 更适合同仓库长期维护
3. 不要求每次换机器都先手动配置一套全局 raylib 环境

### Planned Folder Layout

```txt
Glory Arena/
  vendor/
    raylib/
  assets/
    fonts/
```

当前状态：

1. 官方 `raylib` 源码已经 vendored 到 `vendor/raylib/`
2. 中文字体资源已经放到 `assets/fonts/`

后续预期：

1. `vendor/raylib/` 继续作为项目本地依赖来源
2. `assets/fonts/` 继续作为图形界面字体资源目录

## Build Strategy

### Console Build Stays

当前控制台版本构建脚本保留：

- `.vscode/build-msvc.cmd`

原因：

1. 现在它已经稳定可用
2. 未来图形化阶段应该新增窗口版本构建入口，而不是直接打断已有控制台验证链路

### Planned Future Build Split

后续应区分两条构建路径：

1. 控制台原型构建
- 用来快速验证战斗逻辑

2. 窗口版构建
- 用来验证 raylib 窗口、绘制和 UI

这样可以避免：

1. 每次改战斗逻辑都必须拉起图形窗口
2. 可视化集成出问题时把基础逻辑验证链一起拖坏

### Confirmed raylib Build Path

当前已经验证可行的依赖构建入口：

- `tools/build-raylib-lib.ps1`

这个脚本会：

1. 调用官方 `vendor/raylib/projects/VS2022/raylib/raylib.vcxproj`
2. 使用本机 Build Tools 的 `MSBuild.exe`
3. 在启动子进程前净化环境变量，避免 Windows 下 `Path/PATH` 重复导致的 MSBuild 失败

当前已验证输出：

- `vendor/raylib/projects/VS2022/raylib/build/raylib/bin/x64/Release/raylib.lib`

## Font Strategy

### Chosen Approach

第一版图形化不使用默认字体承担中文显示。

采用“项目内显式字体资源”策略：

1. 准备一个能覆盖中文字符的 TTF/OTF 字体
2. 把它放进 `assets/fonts/`
3. 在 raylib 中通过自定义字体加载接口使用它

### Recommended First Font

优先建议使用开源、可再分发的中文字体资源，例如：

- `NotoSansCJKsc-Regular.otf`

选择理由：

1. 覆盖中文场景更稳
2. 适合 UI 文本
3. 比依赖系统字体更可复现

### Explicit Non-Choice

当前不建议把 Windows 系统字体当成长期方案。

例如不把“依赖本机存在微软雅黑”作为项目前提，因为：

1. 换机器容易不一致
2. 不利于仓库复现
3. 不适合作为项目级稳定依赖

## Implementation Notes For raylib

图形化阶段应默认采用：

1. 自定义字体加载
2. 结构化状态驱动 UI
3. 继续保留控制台输出作为调试辅助，而不是唯一界面来源

## First Practical Milestone Prep

在真正写窗口代码前，应先满足这几个准备条件：

1. `vendor/raylib/` 目录结构就位
2. `assets/fonts/` 目录结构就位
3. 明确窗口版 build 脚本名字和输出位置
4. 确认第一版窗口只做“只读战斗展示”

## Next Action

下一步进入实现时，优先顺序应为：

1. 新增窗口版 build 脚本
2. 开一个最小窗口并验证中文文字绘制
3. 再开始把战斗状态接入窗口
