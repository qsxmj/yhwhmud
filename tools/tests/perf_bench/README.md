# 隔离性能基准（perf_bench）

在临时沙盒 MUDLIB 中运行真实守护进程与公共头文件，测量常用命令、查看、聊天、时间、存档与对象加载等热路径的单次耗时。不读写玩家存档、不连接外部服务、不修改仓库。

## 运行

需要 Node.js 18+、Git 和 FluffOS 驱动（支持 `.lpc`）。

```sh
# 单次运行
node tools/tests/perf_bench/run.mjs --driver <driver 路径> --json tools/tests/perf_bench/after.json

# 多次运行取中位数，压低调度噪声
node tools/tests/perf_bench/run.mjs --driver <driver 路径> --repeat 3 --json tools/tests/perf_bench/after.json

# 与基线比较，只列出差距达到指定倍数的指标
node tools/tests/perf_bench/compare.mjs tools/tests/perf_bench/baseline.json tools/tests/perf_bench/after.json --min-ratio 1.1
```

`--driver` 省略时使用 `bin/driver.exe`。`--json` 的输出结构为 `{ 指标名: { name, unit, rounds, total_ns, avg_ns } }`。

## 文件

| 文件 | 说明 |
|---|---|
| `bench.lpc` | 在沙盒 `tests/bench.lpc` 中运行的基准探针，输出 `BENCH JSON: ...` 并以 `BENCH PASS` 结束。 |
| `bench_actor.lpc` | 基准用的轻量角色对象，避免依赖玩家存档。 |
| `master.lpc` | 沙盒 master，连接后触发探针并输出结果。 |
| `run.mjs` | 搭建沙盒、启动驱动、解析结果、汇总多次中位数。 |
| `compare.mjs` | 对比两份 JSON，输出每项指标的加速倍数。 |
| `baseline.json` | 优化前的基线快照，用于对比。 |
| `after.json` | 最近一次优化后的结果快照。 |

## 指标说明

- `command.*`：命令查找（`look`/`score`/`hp` 等命令入口）与命令表 `rehash`。
- `look.*`：房间描述（含室外）、物品列表、带任务发布者 NPC 的房间描述，以及各子步骤。
- `nature.outdoor_room_description`：室外天时描述。
- `ansi.color_filter_plain`：不含颜色占位符文本的颜色展开。
- `emote.*`：表情定义查询与 `do_emote`。
- `channel.*`：各频道发言、日志与在线玩家遍历。
- `chinese.*`：数字转换、中英查词与反查。
- `time.*` / `nature.*`：游戏时间与天气时刻查询。
- `event.*`：事件登记与列表。
- `hp.*`：`hp` 命令用到的角色数值查询。
- `dbase.*`：存档字段读写与保存库查询。
- `object.*`：对象加载与重载房间。
- `message.*`：房间内消息可见性判断。

## 注意

- 指标只反映本机、当前驱动版本的相对成本，不同机器之间的绝对值不可直接比较。
- `object.reload_room`、`command.rehash_4dirs` 受磁盘与文件数量影响，波动较大，通常不是优化目标。
- 基线快照中的部分探索性指标（`look.has_quest_real`、`hp.query_int` 等）在整理探针时已移除，不再参与比较。
