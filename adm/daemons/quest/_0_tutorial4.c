/**
 * @file tutorial.c
 * @author 雪风@mud.ren
 * @brief 新玩家指引任务
 * @version 1.0
 * @date 2022-07-15
 *
 * @copyright Copyright (c) 2022
 *
 */

#include <ansi.h>

void create() { seteuid(getuid()); }

// 說明此檔是任務
int isQuest() { return 1; }

/** 此任務是否能重複解
    return 0  不能重複
    return 1  可重複
    建議最好設定不能重複
 */
int isNewly() { return 0; }

// 此任务可否放弃，特殊任务可限制放弃
int noGiveUp() { return 0; }

// 任務名稱
string getName() {
    return FCC(118) "郭府报到" NOR;
}

// 任務描述
string getDetail() {
    string msg;

    msg = HIG "到襄阳郭府门前向武敦儒报到（ask wu dunru about quest）。\n" NOR;
    msg += "报到无须进府，已拜师或经验超过五千也能交差。若他没听清，再问一遍。\n";
    msg += "进府须经验不超过五千。报到可得经验，有意进府者可先向他请缨（join 郭府）。\n";
    msg += HIY "进府后须在府内锻炼到四万经验，回大门找武敦儒才能离开。\n\n" NOR;
    msg += "用 Mudlet 可自动寻路（gtr 1013）。\n";
    msg += "从扬州客店往西、北、东、东到马厩，骑马前往襄阳（rideto xiangyang）。\n";
    msg += "从襄阳中央广场往西，再往北便是郭府大门。\n";
    return msg;
}

// 任務等級
int getLevel() {
    return 1;
}

/* 接受任務的前置條件，可能是
        1. 等級需求
        2. 職業需求
        3. 種族需求
        4. 已完成某些任務需求
    等等，應可以自由發揮才是。
    回傳非零值表示符合條件。
 */
int preCondition(object player) {
    return player->isSolved(F_QUEST("_0_tutorial3"));
}

// 接受任務的NPC  (以檔名來識別，注意加上`.c`)
string getAssigner() {
    return "/u/mudren/npc/butong.c";  // 周不通
}

// 接受任務時的訊息
string *getAssignMessage() {
    // $ME為NPC, $YOU為player
    string *msg = ({
        "$ME对$YOU说道：" HIG "请到襄阳郭府门前向武敦儒报到（ask wu dunru about quest）。\n" NOR,
        "$ME对$YOU说道：" HIG "报到无须进府。进府须经验不超过五千，有意帮忙可先请缨（join 郭府）。\n" NOR,
        "$ME对$YOU叮嘱道：" HIY "一旦进府，须在府内锻炼到四万经验，回大门找武敦儒才能离开。\n" NOR,
    });
    return msg;
}

// 任務須要殺死某些怪物(以檔名來識別，注意加上`.c`)，若不需要則 return 0
mapping getKill() {
    return ([]);
}

// 任務須要取得某些物品(以檔名來識別，注意加上`.c`)，若不需要則 return 0
mapping getItem() {
    return ([]);
}

// 完成任務的條件除了系統提供的
// 1. 搜集物品
// 2. 殺了足夠數量的怪物之外
// 有需要的話，還可以自訂完成任務條件
// return 1;為滿足條件, return 0;為失敗
int postCondition(object player, object npc) {
    object gate;

    if (player->query("mark/guofu_ok") || player->query("mark/guofu_out") ||
        player->query("mark/guofu_over") || mapp(player->query("family")))
        return 1;

    // 拒绝超出经验门槛者时不写标记。任务已核对武敦儒，未入府者在大门当面报到即可。
    gate = find_object("/d/wuguan/guofu_gate");
    return objectp(gate) && environment(player) == gate && objectp(npc) && environment(npc) == gate;
}

// 完成任務的NPC (以檔名來識別，注意加上`.c`)
string getRewarder() {
    return "/d/wuguan/npc/wudunru.c";  // 武敦儒
}

// 完成任務時的訊息
string *getRewardMessage() {
    // $ME為NPC, $YOU為player
    string *msg = ({
        CYN "$ME向$YOU抱拳道：" HIG "少侠已在郭府门前报到，回扬州时替我向周不通问好。\n" NOR,
        CYN "$ME对$YOU说道：" HIG "进府帮忙须经验不超过五千。一旦进府，就得在府内锻炼到四万经验，回大门找我才能离开。\n" NOR,
    });
    return msg;
}

string getReward() {
    string msg = " - 经验：500+\n"
        " - 潜能：100+\n"
        " - 江湖阅历：10+\n";
    return msg;
}

/** 任務獎勵
    獎勵應該能自由發揮，如：
        1. 獲得經驗
        2. 獲得物品
        3. 獲得短暫Buff
        4. 習得某技能
        5. 更改玩家狀態, ex: 轉職
 */
void reward(object player, object npc) {
    int exp, pot, sc;

    exp = 500 + random(50);
    pot = 100 + random(20);
    sc = 10 + random(5);

    GIFT_D->work_bonus(player, ([
        "exp": exp,
        "pot": pot,
        "score": sc,
    ]));
}
