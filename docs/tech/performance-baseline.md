# 热路径性能基线

本文记录 2026-12 针对常用命令与热路径的一次性能整理及其验证方式。基准工具见 [`tools/tests/perf_bench/`](../../tools/tests/perf_bench/README.md)。

## 结论

在隔离沙盒（FluffOS v2026.0712.3 系驱动、3 次运行取中位数）下，与 `tools/tests/perf_bench/baseline.json` 相比：

| 指标 | 优化前 (ns) | 优化后 (ns) | 倍数 |
|---|---:|---:|---:|
| `look.inventory` | 150,167 | 5,217 | x28.78 |
| `look.look_room_assigner` | 346,829 | 15,114 | x22.95 |
| `command.look_main` | 172,153 | 9,552 | x18.02 |
| `look.look_room` | 167,649 | 9,365 | x17.90 |
| `emote.query_emote` | 633 | 210 | x3.01 |
| `command.hp_main` | 19,630 | 15,482 | x1.27 |

其余指标在噪声范围内。`object.reload_room` 与 `command.rehash_4dirs` 主要受文件 IO 影响，不作为优化目标。

第二轮（室外天时描述与颜色展开，单独对比旧实现）：

| 指标 | 优化前 (ns) | 优化后 (ns) | 倍数 |
|---|---:|---:|---:|
| `look.look_room_outdoor` | 112,879 | 4,505 | x25.06 |
| `nature.outdoor_room_description` | 107,490 | 192 | x559.8 |
| `ansi.color_filter_plain` | 104,768 | 102 | x1027 |

## 改动概要

- **查看房间**（`cmds/std/look.c`）：房间物品列表由三次 `filter_array` 改为一次遍历分类；任务标记先用 `QUEST_D->get_assigner_index()` 按物品文件名筛选，只有登记为任务发布者的物品才调用 `hasQuest()`。
- **任务发布者索引**：`QUEST_D->get_assigner_index()` 返回按 NPC 文件名索引的任务列表；查看房间时只对索引中出现的物品调用 `hasQuest()`，其余物品直接跳过。
- **中文查词**（`adm/daemons/chinesed.c`）：`find_skill()` 原先每次遍历整张词典，现维护 `reverse_dict` 反查索引，在 `restore()`、`add_translate()`、`remove_translate()` 后重建；`data()` 返回副本，防止外部修改内部字典。同名译文仍取 `keys(dict)` 顺序的第一项。
- **表情定义**（`adm/daemons/emoted.c`）：`query_emote()` 的展开结果按 pattern 缓存，`set_emote()`、`delete_emote()` 时整体失效。
- **地图绘制**（`adm/daemons/mapd.c`、`cmds/std/map.c`）：地图正文解析为布局并缓存，按地点名定位后只重绘带标记的行；`query_maps()` 直接接收地点列表，替代逐地点重复解析与 `replace_string`。
- **`hp` 命令**（`cmds/usr/hp.c`）：`max_food_capacity()`、`max_water_capacity()` 等重复查询只取一次。
- **室外天时**（`adm/daemons/natured.c`）：`outdoor_room_description()` 原先每次对阶段文本执行整轮 `color_filter`；现按阶段预展开描述并缓存，首次取用时构建，阶段数据变化时随 `create()` 重建。
- **颜色展开**（`adm/single/simul_efun/ansi.c`）：`color_filter()` 对不含 `$` 的文本直接返回，`filter_color()` 对不含 `ESC` 的文本直接返回，避免无谓的整轮 `replace_string`。

玩家可感知的变化已记入 `help/changelog`；纯内部加速不写入玩家日志。

## 验证

- `node tools/tests/perf_bench/run.mjs --driver <driver> --repeat 3 --json tools/tests/perf_bench/after.json` 后与 `baseline.json` 对比。
- `node tools/tests/test_text_lookups.mjs <driver>` 验证房间/物品查看、地图与中文查词结果；附加基线提交参数可对比新旧实现的耗时。
- 修改 LPC 文件需执行 `node tools/format_lpc.mjs <文件>` 与 `--check`。
