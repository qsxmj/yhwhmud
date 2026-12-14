# 出生与新手引导：现状与优化方向

第一至三节保留评审时的源码核对记录和问题清单。第四节为优化方案，第五节为执行约束。本轮实际改动、验收结果及与方案的差异见[第六节](#六实施状态)，玩家公告见 [help/changelog](../../help/changelog)。

## 一、投胎与出生点

出生点定义在 [`d/register/yanluodian.c`](../../d/register/yanluodian.c) 的 `born` 映射，玩家在阎罗殿 `look paizi` 看到编号列表。

| 投胎指令 | `born` | `born_family` | 起始房间 | 姓氏 |
| --- | --- | --- | --- | --- |
| `born 扬州人氏` | 扬州人氏 | `"没有"` | `/d/city/kedian` 扬州客店 | 不改 |
| `born 欧阳世家 [名字]` | 西域人氏 | 欧阳世家 | `/d/baituo/dating` 白驼大厅 | 姓欧阳 |
| `born 关外胡家 [名字]` | 关外人氏 | 关外胡家 | `/d/guanwai/xiaowu` 小茅屋 | 姓胡 |
| `born 中原苗家 [名字]` | 中原人氏 | 中原苗家 | `/d/zhongzhou/miaojia_houting` 苗家后厅 | 姓苗 |
| `born 段氏皇族 [名字]` | 大理人氏 | 段氏皇族 | `/d/dali/wangfugate` 王府大门 | 姓段 |
| `born 慕容世家 [名字]` | 江南人氏 | 慕容世家 | `/d/yanziwu/cuixia` 翠霞堂 | 姓慕容 |

投胎流程（`do_wash` / `do_born`）：

- 必须先用 `washto` 定好四项先天属性（各 10–30、总和 80），转世角色可跳过。
- 指令必须含中文地名；世家可在第二参数指定名字，校验中文、字数与重名。
- 投胎保留 `armor_type` 装备与《武林外传》（`heros book`），其余带价物品落回地面、无价物品销毁。
- 起始房间写入 `startroom`，同时设 `age = 14`、`registered = 1`，再由 `UPDATE_D->born_player()` 按性格与先天属性发放特殊技能。
- 十六岁再登录时由 [`adm/daemons/logind.c`](../../adm/daemons/logind.c) 送往世外桃源（`/d/register/entry`）选天性（`help gift`）。

现状差异：

- 只有扬州客店是安全区。五个世家起始房都没有 `no_fight`。白驼大厅有欧阳锋，小茅屋有胡斐，苗家后厅有苗人凤，镇南王府大门由褚万里把守，翠霞堂有阿朱与邓百川。
- `do_born` 中 `if (mapp(dest["family"]))` 的自动拜师分支当前无任何数据命中（死代码），世家出身只改姓与写 `born_family`，不会自动拜师。
- `born_family` 的 `唐门世家`、`山东商家` 判断仍散落在 [`kungfu/class/tangmen/tangmen.h`](../../kungfu/class/tangmen/tangmen.h)、[`d/shaolin/shang_men.c`](../../d/shaolin/shang_men.c) 等，但投胎列表不提供这两个出身。
- [`adm/daemons/updated.c`](../../adm/daemons/updated.c) 有按 `born` 反推 `born_family` 的旧档兼容逻辑，仅对缺失该字段的转世角色生效。

## 二、新手引导现状

### 2.1 出生文书

[`d/register/npc/dizangwang.c`](../../d/register/npc/dizangwang.c) 在投胎前塞一本《武林外传》（[`clone/misc/newbie_book.c`](../../clone/misc/newbie_book.c)），`read book` 打开 `help newbie`。该文件在同一处留有 `// todo 增加新手游戏基本操作教学`，逐条操作教学尚未实现。

### 2.2 七环引导任务

任务定义在 `adm/daemons/quest/_0_tutorial1..7.c`，发布者与多数结算者是扬州客店的老玩家化身 NPC 周不通（[`u/mudren/npc/butong.c`](../../u/mudren/npc/butong.c)）。

| 环 | 名称 | 可接条件 | 完成条件 | 结算 NPC |
| --- | --- | --- | --- | --- |
| 1 | 第一份工作 | `combat_exp < 10000` | `mark/job_smith >= 20` | 周不通 |
| 2 | 我是有钱人 | 已完成 1 | `balance >= 2000`（二十两） | 周不通 |
| 3 | 民以食为天 | 已完成 2 | 交出 `/d/items/food/baozi` | 周不通 |
| 4 | 郭府打工（9527？） | 已完成 3 | 恒真，需能走到郭靖面前 | 郭靖 |
| 5 | 拜师学艺 | 已完成 4 | `mapp(family)` | 周不通 |
| 6 | 每日福利 | 已完成 5 | `mapp(query("festival"))` | 周不通 |
| 7 | 师门任务 | 已完成 6 | `quest_count >= 5` | 周不通 |

- 领取与结算走通用链路：`ask <npc> about quest`（[`cmds/std/ask.c`](../../cmds/std/ask.c) 先 `QUEST_D->completeQuest` 再 `askQuest`），交物品走 NPC 的 `accept_object` → `QUEST_D->doReward`。
- 可发现性依赖 [`cmds/std/look.c`](../../cmds/std/look.c) 对 `QUEST_D->hasQuest()` 为真的 NPC 名字前加闪烁的「！」。
- 全部链环 `isNewly()` 返回 0（不可重复），`preCondition` 只用「已完成上一环」串联，**没有任何出生地限制**：任何出身走到扬州客店都能接。
- 每环奖励为 `500 + random(50)` 经验、`100 + random(20)` 潜能、`10 + random(5)` 江湖阅历；第 7 环另给 `50 + random(5)` 门派贡献。

### 2.3 相关数值

| 事项 | 数值 | 出处 |
| --- | --- | --- |
| 打铁每次 | 20–29 经验、50–99 文 | [`inherit/char/smith.c`](../../inherit/char/smith.c) `reward()` |
| 二十两白银 | 2000 文（一两 100 文） | [`clone/money/silver.c`](../../clone/money/silver.c) |
| 入郭府 | `join 郭府`，须 `combat_exp <= 5000` | [`d/wuguan/npc/wudunru.c`](../../d/wuguan/npc/wudunru.c) `do_join` |
| 郭府内工作每次 | 50–69 经验、25–34 潜能、1–5 两 | [`d/wuguan/npc/yelvqi.c`](../../d/wuguan/npc/yelvqi.c) `do_task` |
| 离开郭府 | 须 `combat_exp >= 40000`，回大门触发武敦儒 | `wudunru.c` `init`、[`d/wuguan/guofu_gate.c`](../../d/wuguan/guofu_gate.c) `valid_leave` |
| 郭府内可拜师 | 无（郭靖 `attempt_apprentice` 恒定拒绝） | [`d/wuguan/npc/guojing.c`](../../d/wuguan/npc/guojing.c) |
| 每日祈福 | 潜能下限 5000，死亡保护最多 9 层 | [`d/city/wumiao2.c`](../../d/city/wumiao2.c) `do_pray` |

## 三、问题清单（已核实）

| 编号 | 位置 | 事实 | 影响 |
| --- | --- | --- | --- |
| N-01 | `_0_tutorial1.c` `preCondition` 与 `wudunru.c` `do_join` | 第 1 环放行 `combat_exp < 10000`，郭府只收 `<= 5000`，而第 4 环的结算 NPC 郭靖在府内 | `combat_exp` 在 5000–9999 的角色可接第 1 环，做完 1–3 环（约 +1650 经验）后无法入府，第 4 环永久无法完成，5–7 环随之阻塞 |
| N-02 | `guojing.c` `init`、`guofu_gate.c` `valid_leave` | 有 `killer` 状态会被设 `mark/guofu_over` 并拒绝入内 | 同上，形成第二条死路 |
| N-03 | `wudunru.c` 出府条件 | 入府后须练到 40000 经验才能离开，期间郭府内无处拜师 | 第 4 环完成后玩家被锁在约 580 次打工中，第 5–7 环全部延后 |
| N-04 | `help/tutorial` | 写「条件：经验低于 10 万的玩家」 | 与代码 `combat_exp < 10000` 不符 |
| N-05 | `_0_tutorial4.c` | 任务名「郭府打工（9527？）」 | 电影梗，非武侠语境且不表达任何信息 |
| N-06 | `_0_tutorial2.c` | 「了解如何取钱和取钱」 | 错别字 |
| N-07 | `_0_tutorial6.c` | 「周末奖励双倍，节日四倍」 | 实际为周末 ×2、节日 ×2、绑定手机 ×2，可叠乘 |
| N-08 | 各环 `getDetail` | 寻路只给 mudlet 客户端 `gtr` 指令 | 非 mudlet 客户端玩家拿不到可执行路线 |
| N-09 | `help/quest`、`cmds/usr/quest2.c` | `quest2` 只在命令自身 `help()` 里说明，`help/quest` 未提，也没有 `help/quest2` 文件 | 玩家按提示输入 `help quest2` 只得到命令用法，缺少任务管理总览 |
| N-10 | `do_born` | 投胎成功后没有任何「找周不通」提示 | 五个世家出身出生在门派腹地，不知道扬州有引导 |
| N-11 | `clone/misc/newbie_book.c` | 《武林外传》可丢弃或出售，无补领入口 | 玩家丢失后无法再看 `help newbie` |
| N-12 | `d/register/npc/dizangwang.c` | `// todo 增加新手游戏基本操作教学` 未实现 | 出生后没有 `look`/`score`/`i` 等基础操作引导 |
| N-13 | `_0_tutorial1/6/7` `postCondition` | 用累计值判定（`mark/job_smith`、`festival`、`quest_count`） | 接任务前做过同样的事会立即判定完成 |
| N-14 | 七环任务链 | 无任何整体进度提示 | 玩家不知道共 7 环、自己在第几环 |
| N-15 | `do_born`、`tangmen.h`、`shang_men.c` | `dest["family"]` 分支不可达；`唐门世家`、`山东商家` 判定无投胎入口 | 阅读歧义，易被误当作现有玩法 |

## 四、优化方向

### P0 解除死路（必做）

#### P0-1 第 4 环改为府门前报到

目标：任何 `combat_exp` 在 10000 以下的角色都能完成第 4 环，进府成为可选而非必经。

改动：

- `adm/daemons/quest/_0_tutorial4.c`
  - `getRewarder()` 改为 `/d/wuguan/npc/wudunru.c`（府外大门，无需入府）。
  - `postCondition()` 改为「已入府、已出府、被拒入府或已拜师」之一：`mark/guofu_ok`、`mark/guofu_out`、`mark/guofu_over`、`mapp(family)`。
  - `getName()` 去掉「9527？」；`getDetail()`、`getAssignMessage()`、`getRewardMessage()` 改为「到襄阳郭府门前向武敦儒报到」，并说明：进府需经验不超过五千，进府后须在府内锻炼到四万经验、回大门找武敦儒才能离开；已有门派或经验已超过五千的侠客只需到门前报到。
- 不改郭府的入门经验、出府经验、打工奖励与郭靖授艺条件。

取舍说明：把 `mapp(family)` 纳入完成条件后，已拜师的角色不必再去郭府，教学意图被削弱；这是为了消除不可恢复的死路而做的让步，若后续另设替代方案再收紧。

验收：

- `combat_exp` 8000 且无门派的角色能在郭府门前 `ask wu dunru about quest` 完成第 4 环并只收到一次奖励。
- `mark/guofu_ok` 或 `mark/guofu_over` 的角色同样能完成。
- 已完成的角色重复询问不再发奖。
- `node tools/test_gameplay.mjs` 通过。

#### P0-2 提示郭府锁定

目标：玩家在第 5 环被留在郭府时不误以为任务损坏。

改动：`_0_tutorial5.c` 的 `getDetail()` 与 `getAssignMessage()` 增补说明——若已进入郭府，须在府内锻炼到四万经验并回大门找武敦儒离开，之后才能出门拜师。

验收：任务描述覆盖该情形，且不改变任何数值。

### P1 文案与帮助（必做）

- `help/tutorial`：把「经验低于 10 万」改为「经验低于 1 万」；补充第 4 环可在府门前报到、进府条件 5000、出府条件 40000；在总览中说明共 7 环且不可跳过。
- `_0_tutorial2.c`：「了解如何取钱和取钱」改为「存钱和取钱」。
- `_0_tutorial6.c`：改为「每天可祈福一次，周末与节日各自加倍，绑定手机号再翻倍」。
- 各环 `getDetail()`：`gtr` 提示后补一句通用路线说明，避免只对 mudlet 客户端有效。
- `help/quest`：顶部补 `quest2` 用法与 `help quest2` 指引；新增 `help/quest2`，内容与 `cmds/usr/quest2.c` 的 `help()` 文本一致。

验收：`help tutorial`、`help quest`、`help quest2`、`help newbie` 显示正常，数值与代码一致；所有玩家可见文本符合武侠语境，不出现实现术语。

### P2 出生点体验（必做）

- `d/register/yanluodian.c` `do_born` 成功分支末尾增加一条面向全部出生点的提示：扬州客店有周不通可领新手引导（`ask butong about quest`、`help tutorial`），并提示 `help newbie`。
- 阎罗殿 `item_desc/paizi` 增一行说明世家出身的含义（改姓、部分门派只收本家），避免玩家以为选错。
- 周不通支持补领《武林外传》：玩家身上没有且未补领过时给一本并记录，已领过则说明一次。
- `d/register/npc/dizangwang.c` 的 `todo`：实现最小版基础操作提示（`look`、`score`、`i`、`help newbie`），不做教程框架；若决定不做，删除该 todo 并在本文件记录原因。

验收：六个出生点首次投胎后都能看到引导提示；丢失《武林外传》的角色可补领一次且不能重复刷取；物品发放遵守背包容量与落地规则。

### P3 可选（其中增量判定、引导进度与出生点保护已实施）

- 第 1、6、7 环改为「接任务后的增量」判定，消除累计值造成的秒完成。
- 周不通问候时显示「新手引导 N/7」进度。
- 清理 `do_born` 的 `dest["family"]` 死分支与不可达的 `唐门世家`、`山东商家` 判断，或在文档中明确保留原因（仍未实施）。
- 把周不通从 `/u/mudren/npc/` 迁入 `d/` 目录，同步 `d/city/kedian.c` 与七个任务文件的 `getAssigner`/`getRewarder`（仍未实施）。
- 为五个世家起始房补 `no_fight` 或安全期保护，与扬州客店对齐。

## 五、执行约束

- 遵循 [`AGENTS.md`](../../AGENTS.md)：UTF-8、LF、四空格缩进；玩家可见文本必须符合武侠语境，不出现内部路径、实现术语或异常原文；不改存档字段名、物品身份与既有数值玩法。
- 修改 LPC 后对本次涉及的文件执行 `node tools/format_lpc.mjs <文件...>`，再执行 `node tools/format_lpc.mjs --check <文件...>`。
- 行为改动后执行 `node tools/test_gameplay.mjs`；无法启动驱动或 Python 环境时说明原因，不得声称已验证。
- 玩家可感知的变化必须在同一次变更中更新 [`help/changelog`](../../help/changelog)，沿用日期倒序与游戏内显示格式。
- 只改本文件列出的路径，不修改 `mudcore/`、`fluffos/`、`ai/`；`help/newbie` 与既有帮助文件仅在确有事实错误时改动。

## 六、实施状态

| 项 | 状态 | 验证方式或原因 |
| --- | --- | --- |
| P0-1 第 4 环改为府门前报到 | 已完成 | 真实驱动下向周不通领任务、向武敦儒报到。覆盖无门派且无标记的 5000、8000 经验角色及原方案四种条件，核实只发一次奖励并解锁第 5 环。 |
| P0-2 郭府锁定提示 | 已完成 | 核对第 5 环详情、领取提示，实测 5000 可入、5001 被拒，39999 不可离府、40000 回大门可离府。 |
| P1 文案与帮助 | 已完成 | 核对七环路线和说明，实测 `help tutorial`、`help quest`、`help quest2`、`help newbie`。`help/quest2` 以简体中文列出五种玩家用法，管理员用法保留在命令帮助中。 |
| P2 出生点体验 | 已完成 | 实测六处投胎、地藏王指点、世家说明和原书保留。核验行囊内已有书、一次补领、读档后拒绝重复补领、超重或满载落地、禁落地及交付或保存失败可重试。 |
| P2 补充五家新手指引 | 已完成 | 实测投胎前查本家帮助、投胎后对应提示、拜师、补给、往返扬州、领取首环、向师父学基本内功和向本家长辈领送信差事。扬州出身只收到通用提示。 |
| P3 可选项（增量判定、问候进度、出生点保护） | 已完成 | 第 1、6、7 环改为按接取任务后的基准值增量判定；周不通问候显示「新手引导 N/7」；五处世家出生房补 `no_fight`。死代码清理与周不通迁目录未实施。 |
| 后续关怀：书与退出 | 已完成 | 《武林外传》设 `query_autoload`，退出后重登仍随身携带；原补领一次与背包/落地/保存回退规则不变。 |
| 后续关怀：死亡减免 | 已完成 | `combat_exp < 10000` 且无死亡保护时前 3 次死亡不损失修为，记录 `state/newbie_death_grace`；第 4 次起恢复原死亡惩罚。祈福、生死玄关和既有死亡保护优先规则不变。 |
| 后续关怀：PK 与偷窃保护 | 已完成 | `combat_exp < 10000` 的玩家不能被其他玩家 `kill`、`hit`、`touxi`、`ansuan`、`steal`，组队/同盟攻击同受拦截；主动对该玩家出手（`kill`/`hit` 等）后对其不再受保护。巫师不受此项拦截。 |
| 后续关怀：启程礼包 | 已完成 | 周不通向 `combat_exp < 10000` 的角色一次性发放两个包子、一包金创药、一个烟雾弹和一根大树枝（`ask butong about 新手礼包`）；记录 `state/newbie_pack`，沿用容量、禁落地、保存失败回退；经验满 10000 后拒绝。未调整既有福利金额与打铁/存款数值。 |
| 后续关怀：福利指引与毕业提示 | 已完成 | `help tutorial`、`help newbie`、周不通描述与 `help/changelog` 补充每日福利、`chat @butong`、启程礼包和保护规则；第七环完成提示后续去处（拜师、郭府、祈福、帮助入口）。 |

**五家指引与师承**

阎罗殿 `look paizi` 与投胎后的本家提示共用 `born` 中的帮助名。各家帮助首段列出入门、当地玩法、往返扬州与师门差事，[`help tutorial`](../../help/tutorial) 汇总五家入口。投生世家后仍须拜师，已拜本家可照常领取首环，第五环认可已有师承。

| 本家帮助 | 入门师父 | 赴扬州客店 | 师门差事 |
| --- | --- | --- | --- |
| [欧阳世家](../../help/ouyang) | 扬州北大街欧阳克 | 白驼山内室密道通北大街，往东到客店 | 白驼山大厅欧阳锋 |
| [关外胡家](../../help/hu) | 小茅屋胡斐 | 拜师后由平四送往北京马厩，再乘车 | 小茅屋胡斐 |
| [中原苗家](../../help/miao) | 苗家后厅苗人凤 | 经文定北街到中州马厩乘车 | 苗家后厅苗人凤 |
| [段氏皇族](../../help/duan) | 镇南王府内堂段正淳 | 大理马厩乘车，在襄阳换车 | 镇南王府内堂段正淳 |
| [慕容世家](../../help/murong) | 水云轩慕容复 | 泊舟坞渡太湖，到苏州马厩乘车 | 参合居慕容博 |

马车停在扬州马厩，往西两步、南一步、东一步到客店。车站与可达城镇见 [`mapd.c`](../../adm/daemons/mapd.c)，乘车条件见 [`trans.c`](../../inherit/room/trans.c)。

**第 4 环的实际条件**

[`wudunru.c`](../../d/wuguan/npc/wudunru.c) 对经验超过 5000 的角色只拒绝入府，不写 `mark/guofu_over`。仅检查第四节所列四项会使 8000 经验、无门派且无标记的角色仍无法交差。因此保留四项，另允许玩家与武敦儒同在郭府大门时当面报到。所有角色仍须向武敦儒交差，报到不写郭府标记。实测偶有首次询问只得到闲谈的情况，可再次询问。

**验证记录（2026-12-14）**

10 个 LPC 文件均已执行 `node tools/format_lpc.mjs` 并通过 `--check`。`node tools/test_gameplay.mjs` 默认路径缺少 `bin/driver.exe`，改用 `--driver`、`--python` 指定临时环境中的 FluffOS v2026.1202.0 和 Python 后，7 组共 3524 项通过。独立驱动专项测试 241 项通过，另核对六个客户端的回显。专项测试预置前三环完成记录，未从头连续游玩七环。

补充五家指引后，复跑上述 241 项及五家专项 670 项均通过。五家专项从投胎起实走到客店接首环，再按指引返程。学艺时预置 8000 经验和 50 潜能，领信时预置 10000 经验和 20 阅历，检查委托人及信件入手。未完成送信交差，踏雪、观图等进阶修炼的门槛按源码核对。

统一回归首次运行时，具体武学组的隔离目录只有 `day_phase`，游戏午夜读取 `winter_sun` 失败。未改动回归脚本，使用相同参数复跑后 7 组 3524 项全部通过。

后续关怀补充完成后，`node tools/format_lpc.mjs --check` 所涉 20 个 LPC 文件通过；专项隔离验证 51 项通过，覆盖五处安全区、书随身上线、三次死亡豁免与第四次恢复惩罚、`kill`/`hit`/`touxi`/`ansuan`/`steal` 拦截（含主动挑衅解除）、启程礼包领取与防重复、满背包落地、高经验拒绝、三环增量判定、实际接任务确认后的基线记录及周不通进度问候。原有 241 项出生与引导专项复跑通过，`node tools/test_gameplay.mjs` 7 组 3524 项全部通过。周不通死代码清理与目录迁移未在本次实施。
