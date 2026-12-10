/* 班级：________  学号：________  姓名：________ */

#define _CRT_SECURE_NO_WARNINGS
#include "bgt.h"
#include "hanoi_const_value.h"

/* 菜单库 hanoi_menu.lib 提供的函数 */
int hanoi_menu(int* layer, char* src_tower, char* dst_tower,
    double* step_animation_progress, double* animation_speed);

/* ---------------- 允许使用的静态全局变量 ---------------- */
static int total_steps = 0;                 /* 总移动步数 */
static int move_from[1 << MAX_LAYER];       /* 每一步的起始柱 */
static int move_to[1 << MAX_LAYER];         /* 每一步的目标柱 */
static int tower_disk[3][MAX_LAYER];        /* 柱子上圆盘的编号（自底向上） */
static int tower_count[3];                  /* 柱子上圆盘的数量 */

#define BASE_UNITS 23                       /* 底盘宽度是立柱宽度的 23 倍 */

/* ---------------- 坐标计算 ---------------- */
static int tower_x(int t)
{
    return TowerBaseX + t * (TowerUnitWidth * BASE_UNITS + TowerDistance);
}

static int disk_width(int d)
{
    return (2 * d + 1) * TowerUnitWidth;
}

static int disk_x(int t, int d)
{
    return tower_x(t) + (TowerUnitWidth * BASE_UNITS - disk_width(d)) / 2;
}

static int disk_y(int level)
{
    return TowerBaseY - level * TowerUnitHeight;
}

/* ---------------- 画三根柱子（菜单项 1-5 共用） ---------------- */
static void draw_towers()
{
    int t;
    bgt_set_color(COLORS[MAX_LAYER + 1]);
    for (t = 0; t < 3; t++) {
        bgt_fill_rect(tower_x(t), TowerBaseY,
            TowerUnitWidth * BASE_UNITS, TowerUnitHeight);
        bgt_fill_rect(tower_x(t) + (TowerUnitWidth * BASE_UNITS - TowerUnitWidth) / 2,
            TowerBaseY - TowerUnitHeight * 12,
            TowerUnitWidth, TowerUnitHeight * 12);
    }
}

/* ---------- 画所有圆盘（菜单项 2-5 共用，含移动中的那个） ---------- */
static void draw_disks(int moving, int from_tower, int to_tower, double progress)
{
    int t, i, d, x0, y0, x1, y1, x, y;

    for (t = 0; t < 3; t++) {
        for (i = 0; i < tower_count[t]; i++) {
            d = tower_disk[t][i];
            bgt_set_color(COLORS[d]);
            bgt_fill_rect(disk_x(t, d), disk_y(i + 1), disk_width(d), TowerUnitHeight);
        }
    }
    if (moving <= 0) {
        return;
    }
    x0 = disk_x(from_tower, moving);
    y0 = disk_y(tower_count[from_tower] + 1);
    x1 = disk_x(to_tower, moving);
    y1 = disk_y(tower_count[to_tower] + 1);
    x = x0;
    y = y0;
    if (progress < 1.0 / 3.0) {
        y = y0 + (int)((AnimationTopY - y0) * (progress * 3.0));
    } else if (progress < 2.0 / 3.0) {
        y = AnimationTopY;
        x = x0 + (int)((x1 - x0) * (progress * 3.0 - 1.0));
    } else {
        x = x1;
        y = AnimationTopY + (int)((y1 - AnimationTopY) * (progress * 3.0 - 2.0));
    }
    bgt_set_color(COLORS[moving]);
    bgt_fill_rect(x, y, disk_width(moving), TowerUnitHeight);
}

/* ---------- 唯一的递归函数：计算并存储移动步骤 ---------- */
static void hanoi_steps(int n, int from, int via, int to)
{
    if (n <= 0)
    {
        return;
    }
    hanoi_steps(n - 1, from, to, via);
    move_from[total_steps] = from;
    move_to[total_steps] = to;
    total_steps = total_steps + 1;
    hanoi_steps(n - 1, via, from, to);
}

/* ---------------- 柱面状态 ---------------- */
static void apply_move(int index)
{
    int from = move_from[index];
    int to = move_to[index];
    int d = tower_disk[from][tower_count[from] - 1];
    tower_count[from] = tower_count[from] - 1;
    tower_disk[to][tower_count[to]] = d;
    tower_count[to] = tower_count[to] + 1;
}

/* 生成步骤表，并把前 done 步作用到柱子上 */
static void build_state(int layer, int src, int dst, int done)
{
    int t, i;
    for (t = 0; t < 3; t++) {
        tower_count[t] = 0;
    }
    for (i = 0; i < layer; i++) {
        tower_disk[src][i] = layer - i;
        tower_count[src] = tower_count[src] + 1;
    }
    total_steps = 0;
    hanoi_steps(layer, src, 3 - src - dst, dst);
    for (i = 0; i < done; i++) {
        apply_move(i);
    }
}

/* ---------------- 文字拼装（不用 printf） ---------------- */
static int put_text(char out[], int pos, const char text[])
{
    int i = 0;
    while (text[i] != '\0') {
        out[pos] = text[i];
        pos = pos + 1;
        i = i + 1;
    }
    return pos;
}

static int put_number(char out[], int pos, int value)
{
    char digits[16];
    int n = 0;
    if (value == 0) {
        out[pos] = '0';
        return pos + 1;
    }
    while (value > 0) {
        digits[n] = (char)('0' + value % 10);
        n = n + 1;
        value = value / 10;
    }
    while (n > 0) {
        n = n - 1;
        out[pos] = digits[n];
        pos = pos + 1;
    }
    return pos;
}

/* ---------------- 说明文字 ---------------- */
static void draw_status(int item, int layer, char src, char dst,
    int done, int total, bool paused, bool finished)
{
    char line[128];
    int pos;
    const char* title = "";

    if (item == 1) {
        title = "菜单项 1：在屏幕上画出三根柱子";
    } else if (item == 2) {
        title = "菜单项 2：在起始柱上画出圆盘";
    } else if (item == 3) {
        title = "菜单项 3：第一次移动过程中的一帧";
    } else if (item == 4) {
        title = "菜单项 4：汉诺塔演示的完整实现";
    } else {
        title = "菜单项 5：带交互功能的完整演示";
    }

    pos = put_text(line, 0, title);
    line[pos] = '\0';
    bgt_set_color(TEXT_COLOR);
    bgt_draw_text(StatusTextX, StatusTextY, line, 22);

    pos = put_text(line, 0, "层数 ");
    pos = put_number(line, pos, layer);
    pos = put_text(line, pos, "，起始柱 ");
    line[pos] = src;
    pos = pos + 1;
    pos = put_text(line, pos, "，目标柱 ");
    line[pos] = dst;
    pos = pos + 1;
    line[pos] = '\0';
    bgt_draw_text(StatusTextX, StatusTextY + StatusTextLineHeight, line, 22);

    if (total > 0) {
        pos = put_text(line, 0, "步数 ");
        pos = put_number(line, pos, done);
        pos = put_text(line, pos, " / ");
        pos = put_number(line, pos, total);
        if (finished) {
            pos = put_text(line, pos, "   演示结束");
        } else if (paused) {
            pos = put_text(line, pos, "   已暂停");
        }
        line[pos] = '\0';
        bgt_draw_text(StatusTextX, StatusTextY + StatusTextLineHeight * 2, line, 22);
    }

    if (item == 5) {
        pos = put_text(line, 0, "空格 暂停/继续    R 重置    ←/→ 单步    ESC 返回菜单");
        line[pos] = '\0';
        bgt_draw_text(StatusTextX, StatusTextY + StatusTextLineHeight * 3, line, 22);
    } else if (item != 1) {
        pos = put_text(line, 0, "按 ESC 返回菜单");
        line[pos] = '\0';
        bgt_draw_text(StatusTextX, StatusTextY + StatusTextLineHeight * 3, line, 22);
    }
}

/* ---------------- 画一帧完整画面 ---------------- */
static void show_state(int layer, int src, int dst, int done,
    double progress, bool animate)
{
    int moving = 0;

    build_state(layer, src, dst, done);
    if (animate && done < total_steps) {
        moving = tower_disk[move_from[done]][tower_count[move_from[done]] - 1];
        tower_count[move_from[done]] = tower_count[move_from[done]] - 1;
    }
    draw_towers();
    if (animate && done < total_steps) {
        draw_disks(moving, move_from[done], move_to[done], progress);
    } else {
        draw_disks(0, 0, 0, 0.0);
    }
}

int main()
{
    bgt_open_window(Width, Height, "汉诺塔综合演示");
    bgt_set_background(BACKGROUND_COLOR);

    const int StateMenu = 0;
    const int StateDrawTowers = 1;
    const int StateDrawDisks = 2;
    const int StateDrawMovingDisk = 3;
    const int StateDemo = 4;
    const int StateInteraction = 5;

    int layer = 5;
    char src_tower = 'A';
    char dst_tower = 'C';
    double step_progress = 0.0;
    double animation_speed = 2.0;
    int done = 0;
    bool paused = false;
    bool finished = false;
    bool is_running = true;
    int state = StateMenu;
    int ret;
    int src;
    int dst;
    int total;

    while (bgt_window_is_open() && is_running) {
        if (state != StateMenu && bgt_key_just_pressed(BGT_KEY_ESCAPE)) {
            state = StateMenu;
            paused = false;
        }
        src = src_tower - 'A';
        dst = dst_tower - 'A';
        total = (1 << layer) - 1;
        switch (state) {
        case StateMenu:
            ret = hanoi_menu(&layer, &src_tower, &dst_tower, &step_progress, &animation_speed);
            if (ret == 0) {
                is_running = false;
            } else if (ret > 0) {
                state = ret;
                done = 0;
                paused = false;
                finished = false;
                if (ret != StateDrawMovingDisk) {
                    step_progress = 0.0;
                }
            }
            break;
        case StateDrawTowers:
            draw_towers();
            draw_status(1, layer, src_tower, dst_tower, 0, 0, false, false);
            break;
        case StateDrawDisks:
            show_state(layer, src, dst, 0, 0.0, false);
            draw_status(2, layer, src_tower, dst_tower, 0, 0, false, false);
            break;
        case StateDrawMovingDisk:
            step_progress = step_progress + bgt_delta_time() * animation_speed;
            while (step_progress >= 1.0) {
                step_progress = step_progress - 1.0;
            }
            show_state(layer, src, dst, 0, step_progress, true);
            draw_status(3, layer, src_tower, dst_tower, 0, 0, false, false);
            break;
        case StateDemo:
            if (!finished && done < total) {
                step_progress = step_progress + bgt_delta_time() * animation_speed;
                while (step_progress >= 1.0 && done < total) {
                    step_progress = step_progress - 1.0;
                    done = done + 1;
                }
            }
            if (done >= total) {
                done = total;
                finished = true;
            }
            show_state(layer, src, dst, done, step_progress, !finished);
            draw_status(4, layer, src_tower, dst_tower, done, total, false, finished);
            break;
        case StateInteraction:
            if (bgt_key_just_pressed(BGT_KEY_SPACE)) {
                paused = !paused;
            }
            if (bgt_key_just_pressed(BGT_KEY_R)) {
                done = 0;
                step_progress = 0.0;
                paused = false;
                finished = false;
            }
            if (bgt_key_just_pressed(BGT_KEY_RIGHT) && done < total) {
                done = done + 1;
                step_progress = 0.0;
                paused = true;
                finished = (done >= total);
            }
            if (bgt_key_just_pressed(BGT_KEY_LEFT) && done > 0) {
                done = done - 1;
                step_progress = 0.0;
                paused = true;
                finished = false;
            }
            if (!paused && !finished && done < total) {
                step_progress = step_progress + bgt_delta_time() * animation_speed;
                while (step_progress >= 1.0 && done < total) {
                    step_progress = step_progress - 1.0;
                    done = done + 1;
                }
            }
            if (done >= total) {
                done = total;
                finished = true;
            }
            show_state(layer, src, dst, done, step_progress, !finished);
            draw_status(5, layer, src_tower, dst_tower, done, total, paused, finished);
            break;
        default:
            is_running = false;
            break;
        }
        bgt_update_window();
    }

    bgt_close_window();
    return 0;
}
