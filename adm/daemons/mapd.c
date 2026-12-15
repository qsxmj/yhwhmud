// mapd.c

#pragma optimize
// #pragma save_binary

#include <ansi.h>

// 标识对应的地名
mapping map_short = ([
    "xiyu": "西域",
    "gaochang": "高昌附近",
    "xingxiu": "星宿海",
    "guanwai": "关外",
    "city": "扬州",
    "fuzhou": "福州",
    "xiangyang": "襄阳",
    "suzhou": "苏州",
    "hangzhou": "杭州",
    "quanzhou": "泉州",
    "lingzhou": "灵州",
    "chengdu": "成都",
    "jingzhou": "荆州",
    "jiaxing": "嘉兴",
    "nanyang": "南阳",
    "foshan": "佛山",
    "dali": "大理",
    "changan": "长安",
    "wugong": "武功",
    "hengyang": "衡阳",
    "beijing": "北京",
    "shaolin": "少林",
    "wudang": "武当",
    "emei": "峨嵋",
    "qingcheng": "青城",
    "mingjiao": "昆仑山",
    "quanzhen": "终南山",
    "hengyang": "衡山",
    "taishan": "泰山",
    "huashan": "华山",
    "hengshan": "恒山",
    "songshan": "嵩山",
    "huanghe": "黄河",
    "lingjiu": "天山",
    "gumu": "古墓",
    "meizhuang": "梅庄",
    "tianlongsi": "天龙寺",
    "xueshan": "雪山",
    "taohua": "桃花岛",
    "baituo": "白驼山",
    "shenlong": "神龙岛",
    "yanziwu": "燕子坞",
    "village": "华山村",
    "xiakedao": "侠客岛",
    "xiaoyao": "逍遥林",
    "wanjiegu": "万劫谷",
    "xuedao": "大雪山",
    "guiyun": "归云庄",
    "heimuya": "黑木崖",
    "motianya": "摩天崖",
    "nanhai": "南海之滨",
    "tiezhang": "铁掌山",
    "kaifeng": "开封",
    "ruzhou": "汝州",
    "zhongzhou": "中州",
    "luoyang": "洛阳",
    "lingxiao": "凌霄城",
    "lanzhou": "兰州",
    "wudujiao": "五毒教",
    "honghua": "红花会",
    "kunming": "昆明",
    "jueqing": "绝情谷",
]);

// 标识对应的地图帮助文件(全部在HELP_DIR中)
mapping map_to = ([
    "xiyu": "map_xy",
    "gaochang": "map_xy",
    "xingxiu": "map_xxh",
    "guanwai": "map_gw",
    "city": "map_yz",
    "fuzhou": "map_fz",
    "xiangyang": "map_xi",
    "suzhou": "map_sz",
    "hangzhou": "map_hz",
    "quanzhou": "map_qz",
    "lingzhou": "map_lz",
    "chengdu": "map_cd",
    "jingzhou": "map_jz",
    "jiaxing": "map_jx",
    "nanyang": "map_ny",
    "foshan": "map_fs",
    "dali": ({ "map_dl", "map_dls" }),
    "changan": "map_ca",
    "wugong": "map_wg",
    "hengyang": "map_hy",
    "beijing": "map_bj",
    "shaolin": "map_sl",
    "wudang": "map_wd",
    "emei": "map_em",
    "qingcheng": "map_qc",
    "mingjiao": "map_kl",
    "quanzhen": ({ "map_zn", "map_cyg" }),
    "hengyang": ({ "map_ss", "map_hy" }),
    "taishan": "map_es",
    "huashan": "map_ws",
    "hengshan": "map_ns",
    "songshan": "map_cs",
    "huanghe": "map_hh",
    "lingjiu": "map_ljg",
    "gumu": "map_gm",
    "meizhuang": "map_mz",
    "tianlongsi": "map_tls",
    "xueshan": "map_xss",
    "taohua": "map_thd",
    "baituo": "map_bts",
    "shenlong": "map_sld",
    "yanziwu": "map_yzw",
    "village": "map_hsc",
    "xiakedao": "map_xkd",
    "xiaoyao": "map_xyl",
    "wanjiegu": "map_wjg",
    "xuedao": "map_xdm",
    "guiyun": "map_gyz",
    "heimuya": "map_hmy",
    "motianya": "map_mty",
    "nanhai": "map_nh",
    "tiezhang": "map_tz",
    "kaifeng": "map_kf",
    "ruzhou": "map_rz",
    "zhongzhou": "map_zz",
    "luoyang": "map_ly",
    "lingxiao": "map_lxg",
    "lanzhou": "map_la",
    "wudujiao": ({ "map_wdj", "map_dls" }),
    "honghua": "map_hhh",
    "kunming": "map_km",
    "jueqing": "map_jqg",
]);

// 各地交通联络地
mapping map_trans = ([
    "beijing": ([ "name": "北京", "room": "/d/beijing/majiu", ]),
    "yangzhou": ([ "name": "扬州", "room": "/d/city/majiu", ]),
    "dali": ([ "name": "大理", "room": "/d/dali/majiu", ]),
    "foshan": ([ "name": "佛山", "room": "/d/foshan/majiu", ]),
    "fuzhou": ([ "name": "福州", "room": "/d/fuzhou/majiu", ]),
    "guanwai": ([ "name": "关外", "room": "/d/guanwai/majiu", ]),
    "hangzhou": ([ "name": "杭州", "room": "/d/hangzhou/majiu", ]),
    "lanzhou": ([ "name": "兰州", "room": "/d/lanzhou/majiu", ]),
    "lingzhou": ([ "name": "灵州", "room": "/d/lingzhou/majiu", ]),
    "luoyang": ([ "name": "洛阳", "room": "/d/luoyang/majiu", ]),
    "yongdeng": ([ "name": "永登", "room": "/d/huanghe/majiu", ]),
    "suzhou": ([ "name": "苏州", "room": "/d/suzhou/majiu", ]),
    "xiangyang": ([ "name": "襄阳", "room": "/d/xiangyang/majiu", ]),
    "yili": ([ "name": "伊犁", "room": "/d/xiyu/majiu", ]),
    "chengdu": ([ "name": "成都", "room": "/d/chengdu/majiu", ]),
    "emei": ([ "name": "峨嵋山", "room": "/d/emei/majiu1", ]),
    "emei2": ([ "name": "峨嵋半山", "room": "/d/emei/majiu2", ]),
    "quanzhou": ([ "name": "泉州", "room": "/d/quanzhou/majiu1", ]),
    "jiaxing": ([ "name": "嘉兴", "room": "/d/quanzhou/majiu2", ]),
    "jingzhou": ([ "name": "荆州", "room": "/d/jingzhou/majiu", ]),
    "nanyang": ([ "name": "南阳", "room": "/d/shaolin/majiu1", ]),
    "changan": ([ "name": "长安", "room": "/d/changan/majiu", ]),
    "wugong": ([ "name": "武功镇", "room": "/d/quanzhen/majiu", ]),
    "hengyang": ([ "name": "衡阳", "room": "/d/hengyang/majiu", ]),
    "kaifeng": ([ "name": "开封", "room": "/d/kaifeng/majiu", ]),
    "kunming": ([ "name": "昆明", "room": "/d/kunming/majiu", ]),
    "zhongzhou": ([ "name": "中州", "room": "/d/zhongzhou/majiu", ]),
]);


// 交通连接
mixed connect_info = ({
    ({ "beijing", "guanwai", 300, }),
    ({ "beijing", "lingzhou", 300, }),
    ({ "beijing", "changan", 200, }),
    ({ "beijing", "xiangyang", 180, }),
    ({ "beijing", "luoyang", 160, }),
    ({ "beijing", "nanyang", 150, }),
    ({ "beijing", "kaifeng", 160, }),
    ({ "beijing", "zhongzhou", 150, }),
    ({ "beijing", "yangzhou", 200, }),
    ({ "lingzhou", "yili", 250, }),
    ({ "lingzhou", "kaifeng", 180, }),
    ({ "lingzhou", "lanzhou", 120, }),
    ({ "lingzhou", "yongdeng", 100, }),
    ({ "lingzhou", "changan", 200, }),
    ({ "luoyang", "kaifeng", 140, }),
    ({ "luoyang", "changan", 100, }),
    ({ "luoyang", "yangzhou", 160, }),
    ({ "luoyang", "xiangyang", 100, }),
    ({ "luoyang", "zhongzhou", 120, }),
    ({ "luoyang", "wugong", 80, }),
    ({ "luoyang", "nanyang", 120, }),
    ({ "changan", "yili", 250, }),
    ({ "changan", "lanzhou", 100, }),
    ({ "changan", "wugong", 50, }),
    ({ "changan", "xiangyang", 200, }),
    ({ "changan", "nanyang", 200, }),
    ({ "changan", "kaifeng", 160, }),
    ({ "changan", "zhongzhou", 100, }),
    ({ "changan", "chengdu", 250, }),
    ({ "changan", "jingzhou", 230, }),
    ({ "changan", "yangzhou", 260, }),
    ({ "yangzhou", "nanyang", 100, }),
    ({ "yangzhou", "kaifeng", 120, }),
    ({ "yangzhou", "xiangyang", 150, }),
    ({ "yangzhou", "hengyang", 250, }),
    ({ "yangzhou", "suzhou", 80, }),
    ({ "yangzhou", "zhongzhou", 80, }),
    ({ "yangzhou", "hangzhou", 120, }),
    ({ "yangzhou", "jiaxing", 150, }),
    ({ "nanyang", "kaifeng", 50, }),
    ({ "nanyang", "zhongzhou", 120, }),
    ({ "xiangyang", "chengdu", 200, }),
    ({ "xiangyang", "jingzhou", 80, }),
    ({ "xiangyang", "dali", 400, }),
    ({ "xiangyang", "kunming", 500, }),
    ({ "xiangyang", "hengyang", 200, }),
    ({ "xiangyang", "zhongzhou", 80, }),
    ({ "chengdu", "jingzhou", 140, }),
    ({ "chengdu", "kunming", 220, }),
    ({ "chengdu", "emei", 150, }),
    ({ "chengdu", "dali", 300, }),
    ({ "dali", "jingzhou", 180, }),
    ({ "dali", "kunming", 150, }),
    ({ "emei", "kunming", 120, }),
    ({ "emei", "jingzhou", 140, }),
    ({ "emei", "emei2", 20, }),
    ({ "hengyang", "foshan", 150, }),
    ({ "suzhou", "hangzhou", 80, }),
    ({ "suzhou", "jiaxing", 120, }),
    ({ "suzhou", "quanzhou", 150, }),
    ({ "suzhou", "zhongzhou", 80, }),
    ({ "hangzhou", "jiaxing", 50, }),
    ({ "hangzhou", "quanzhou", 150, }),
    ({ "hangzhou", "fuzhou", 140, }),
    ({ "lanzhou", "yongdeng", 100, }),
    ({ "lanzhou", "yili", 160, }),
    ({ "jiaxing", "fuzhou", 130, }),
    ({ "jingzhou", "kunming", 140, }),
    ({ "fuzhou", "quanzhou", 30, }),
    ({ "kaifeng", "yongdeng", 110, }),
    ({ "kaifeng", "zhongzhou", 100, }),
});

// 查看某个地点是否被MAPD所知晓
public int been_known(string outdoors) {
    return stringp(map_short[outdoors]);
}

// 获得某个户外地点的中文名字
public string query_map_short(string outdoors) {
    string str;

    if (stringp(str = map_short[outdoors]))
        return str;

    return "不详地点";
}

// 获得所有户外地点的集合
public string *query_all_map_zone() {
    return keys(map_short);
}

private string read_map_text(string outdoors) {
    mixed maps;
    string file;
    string map_result;

    if (undefinedp(maps = map_to[outdoors]))
        return "未有详细地图。\n";

    if (stringp(maps)) {
        file = HELP_DIR + maps;
        map_result = read_file(file);
        if (!stringp(map_result))
            map_result = "无法读取地图" + file + "。\n";
        return map_result;
    }

    if (arrayp(maps)) {
        map_result = "";
        foreach (file in maps) {
            if (file_size(HELP_DIR + file) > 0)
                map_result += read_file(HELP_DIR + file);
            else
                map_result += "无法读取地图" + file + "。\n";
        }
        return map_result;
    }

    error("未知错误。\n");
}

// 地图列按字形计数。@R、@N 等标记附在列与列之间，不占列宽。
class MapRow {
    string *letters;
    mapping marks;
}

class MapLayout {
    string colored;
    string *lines;
    class MapRow * rows;
    mapping locations;
}

class MapLocation {
    string *word;
    mixed *starts;
}

#define MAX_LAYOUTS 8
#define MAX_LOCATIONS 128
private mapping layouts = ([]);
private string *layout_order = ({});

private class MapRow parse_row(string line) {
    string *letters;
    string code;
    mapping marks;
    int i, count;

    letters = explode(line, "");
    marks = ([]);
    if (strsrch(line, "@") >= 0) {
        for (i = 0; i < sizeof(letters); i++) {
            if (letters[i] != "@") {
                letters[count++] = letters[i];
                continue;
            }
            code = "@";
            if (i + 1 < sizeof(letters)) code += letters[++i];
            marks[count] = (marks[count] || "") + code;
        }
        letters = letters[0..count - 1];
    }
    return new(class MapRow, letters: letters, marks: marks);
}

private string render_row(class MapRow row, int x, int n) {
    string *parts;
    string code;
    int end, pos;

    end = sizeof(row->letters);
    if (n == 0 || x < 0 || x > end) return "";
    if (n > 0 && n < end - x) end = x + n;
    parts = row->letters[x..end - 1];
    foreach (pos, code in row->marks)
        if (pos >= x && pos < end) parts[pos - x] = code + parts[pos - x];
    return implode(parts, "") + (row->marks[end] || "");
}

// 从可见列 x 取 n 个字符，包含两端的标记。n 为 -1 时取至行尾。
string get_map_line(string line, int x, int n) {
    return render_row(parse_row(line), x, n);
}

// 以读到的全文为键，地图编辑后立即生效。带有标记的输入不进入共享缓存。
private class MapLayout map_layout(string map, int from_file) {
    class MapLayout layout;
    string key;
    string *lines;
    class MapRow * rows;
    int i;

    // 只有文件中的颜色占位符需要展开，mark_map 收到的是显示文本。
    key = (from_file ? "file:" : "text:") + map;
    layout = layouts[key];
    if (layout) return layout;
    if (from_file) map = color_filter(map);
    lines = explode(filter_color(map), "\n");
    rows = allocate(sizeof(lines));
    for (i = 0; i < sizeof(lines); i++) rows[i] = parse_row(lines[i]);
    layout = new(class MapLayout, colored: map, lines: lines, rows: rows, locations: ([]));
    if (strsrch(map, "@") < 0 && strlen(map) <= 8192) {
        if (sizeof(layout_order) == MAX_LAYOUTS) {
            map_delete(layouts, layout_order[0]);
            layout_order = layout_order[1..];
        }
        layouts[key] = layout;
        layout_order += ({ key });
    }
    return layout;
}

// 只有横排整名或能在下一行同列续写的前缀才可能命中。
// 先前的标记也可能使横排改为换行，所以要保留所有可换行的起点。
private class MapLocation locate_name(class MapLayout layout, string name) {
    class MapLocation location;
    mixed *starts;
    string *letters, *below, *word;
    int i, x, y;

    location = layout->locations[name];
    if (location) return location;
    word = explode(name, "");
    starts = ({});
    for (y = 0; y < sizeof(layout->rows); y++) {
        letters = layout->rows[y]->letters;
        below = y + 1 < sizeof(layout->rows) ? layout->rows[y + 1]->letters : ({});
        x = 0;
        while (x < sizeof(letters) - 1) {
            x = member_array(word[0], letters, x);
            if (x < 0) break;
            for (i = 1; i < sizeof(word); i++) {
                if (x < sizeof(below) && below[x] == word[i]) {
                    starts += ({ ({ y, x, 0 }) });
                    break;
                }
                if (x + i >= sizeof(letters) || letters[x + i] != word[i]) break;
            }
            // 第三项为完整横排的结束列，0 表示仍需检查跨行路径。
            if (i == sizeof(word)) starts += ({ ({ y, x, x + i }) });
            x++;
        }
    }
    location = new(class MapLocation, word: word, starts: starts);
    if (sizeof(layout->locations) < MAX_LOCATIONS && sizeof(word) <= 32 && sizeof(starts) <= 128)
        layout->locations[name] = location;
    return location;
}

private int matches_cell(class MapRow row, int x, string letter) {
    return x < sizeof(row->letters) && row->letters[x] == letter && !row->marks[x] && !row->marks[x + 1];
}

// 先横向匹配，换行只能回到起点列。整名匹配后再写标记。
private void mark_at(class MapRow * rows, int *pos, string *name, string begin, string stop) {
    int i, first, width, end, x, y;
    int *widths;
    mapping marks;
    string left, right;

    y = pos[0];
    x = pos[1];
    if (pos[2] && !sizeof(rows[y]->marks)) {
        rows[y] = new(class MapRow, letters: rows[y]->letters, marks: ([ x: begin, pos[2]: stop ]));
        return;
    }
    first = y;
    width = 1;
    widths = ({});
    for (i = 1; i < sizeof(name); i++) {
        if (matches_cell(rows[y], x + width, name[i])) {
            width++;
        } else {
            if (++y == sizeof(rows) || !matches_cell(rows[y], x, name[i])) return;
            widths += ({ width });
            width = 1;
        }
    }
    widths += ({ width });
    foreach (width in widths) {
        // 首次写入时分离这一行，底图和其他玩家共享的只有字形。
        if (!sizeof(rows[first]->marks))
            rows[first] = new(class MapRow, letters: rows[first]->letters, marks: ([]));
        marks = rows[first++]->marks;
        end = x + width;
        // 原有切片在左右两段均保留边界标记，行首的空前缀除外。
        left = marks[x] || "";
        right = marks[end] || "";
        marks[x] = (x ? left : "") + begin + left;
        marks[end] = right + stop + right;
    }
}

private string mark_locations(class MapLayout layout, mixed *names, string begin, string stop) {
    string *lines;
    class MapRow * rows;
    class MapLocation location;
    mixed name;
    int *pos;
    int y;

    if (!arrayp(names)) return layout->colored;
    foreach (name in names) {
        if (!stringp(name)) continue;
        if (!rows) rows = layout->rows[0..];
        if (name == "") continue;
        location = locate_name(layout, name);
        foreach (pos in location->starts) mark_at(rows, pos, location->word, begin, stop);
    }
    if (!rows) return layout->colored;
    lines = layout->lines[0..];
    for (y = 0; y < sizeof(rows); y++)
        if (sizeof(rows[y]->marks)) lines[y] = render_row(rows[y], 0, -1);
    return implode(lines, "\n") + "\n";
}

public string mark_map(string map, string name) {
    return mark_locations(map_layout(map, 0), ({ name }), "@R", "@N");
}

// 不传地点时保留原图颜色，传入时按玩家绘制顺序标记。
public varargs string query_maps(string outdoors, mixed *names) {
    return mark_locations(map_layout(read_map_text(outdoors), 1), names, WHT, NOR);
}

// 获得所在某个地点的地图并标记当前所在的位置
public string marked_map(object env) {
    mixed maps;
    string file;
    string outdoors;
    string map_result;
    int result_ok;

    if (!objectp(env))
        return "这里无法获得地图。\n";

    if (!stringp(outdoors = env->query("outdoors")))
        return "必须在室外察看所处的具体位置。\n";

    if (undefinedp(maps = map_to[outdoors]))
        return "未有详细地图。\n";

    if (stringp(maps)) {
        return mark_locations(map_layout(read_map_text(outdoors), 1), ({ env->short() }), HIC, NOR);
    } else if (arrayp(maps)) {
        map_result = "";
        result_ok = 0;
        foreach (file in maps) {
            if (file_size(HELP_DIR + file) > 0)
                map_result = read_file(HELP_DIR + file);
            else {
                map_result = "无法读取地图" + file + "。\n";
                result_ok = 1;
                break;
            }

            map_result = mark_locations(map_layout(map_result, 1), ({ env->short() }), "@R", "@N");
            if (strsrch(map_result, "@R") != -1) {
                result_ok = 1;
                break;
            }
        }
        // 所有的地图都没有变化？取第一个
        if (!result_ok) {
            map_result = read_file(HELP_DIR + maps[0]);
            map_result = color_filter(map_result);
        }
    } else
        error("未知错误。\n");

    map_result = replace_string(map_result, "@R", HIC);
    map_result = replace_string(map_result, "@N", NOR);
    return map_result;
}

// 玩家纪录传闻
public int record_rumor(mixed obs, string topic, mixed event_ob) {
    object ob;
    string title;
    int n;

    if (objectp(obs))
        obs = ({ obs });
    else if (!arrayp(obs))
        return 0;

    if (!stringp(title = event_ob->query_detail(topic)))
        return 0;

    if (stringp(event_ob))
        event_ob = base_name(find_object(event_ob));
    else
        event_ob = base_name(event_ob);
    n = 0;
    foreach (ob in obs) {
        if (!playerp(ob) || !ob->query("out_family"))
            continue;
        if (ob->query("rumor/" + topic))
            continue;
        ob->set("rumor/" + topic, event_ob);
        message("vision", "你掏出地图册，翻到最后面，写下了有关『" + topic + "』的记录。\n", ob);
        n++;
    }

    return n;
}

// 获得某个交通地点的信息
public varargs mixed query_trans_info(string to) {
    if (!stringp(to))
        return map_trans;

    return map_trans[to];
}

// 获得交通连接信息
public mapping query_connect_info() {
    return connect_info;
}
