#pragma once
/* -----------------------------------------

         本文件不需要提交、不允许改动

         标准版：柱宽 8、盘高 16、柱间间隔 100

   ----------------------------------------- */

#include "bgt.h" //RGB需要

/* 定义窗口大小 */
const int Width = 1024;
const int Height = 768;

/* 定义用于汉诺塔的全局只读变量（该值为10，不准动） */
const int MAX_LAYER = 10;

/* 基本尺寸：柱宽 w、盘子高度 h、相邻两根柱子底盘的间隔 d */
const int TowerUnitWidth = 8; // 立柱的宽度w
//   1#~10#盘的宽度分别是3w~21w，底座宽度23w
const int TowerUnitHeight = 16; // 盘/底座的高度h，立柱高度为12h
const int TowerDistance = 100;  // 底座之间的距离

/* A 柱底盘左上角的 X/Y 坐标。横向位置由三根柱子的总宽度推出来，保证整体居中 */
const int TowerBaseX =
    (Width - (TowerUnitWidth * 23 * 3 + TowerDistance * 2)) / 2;
const int TowerBaseY = 390;

const int AnimationLiftHeight = 44; // 盘子抬起后，最高点高出柱顶的距离
const int AnimationTopY =
    TowerBaseY - TowerUnitHeight * 12 - AnimationLiftHeight; // 盘子移动到最顶上时，上沿的 y 坐标

/* 演示状态下几行说明文字的位置：左上角坐标与行距 */
const int StatusTextX = TowerBaseX;
const int StatusTextY = TowerBaseY + TowerUnitHeight + 34;
const int StatusTextLineHeight = 30;

/* 颜色 */
const unsigned int BACKGROUND_COLOR = bgt_rgb(18, 18, 20);       // 背景颜色
const unsigned int PANEL_COLOR = bgt_rgb(30, 30, 34);            // 面板颜色
const unsigned int PANEL_SHADOW_COLOR = bgt_rgba(0, 0, 0, 0x88); // 面板阴影颜色
const unsigned int TEXT_COLOR = bgt_rgb(220, 220, 220);          // 文本颜色
const unsigned int HIGHLIGHT_BACKGROUND_COLOR =
    bgt_rgb(200, 200, 200);                                    // 高亮颜色
const unsigned int HIGHLIGHT_TEXT_COLOR = bgt_rgb(18, 18, 20); // 高亮文本颜色

/* 定义底座和盘子的颜色*/
const unsigned int COLORS[MAX_LAYER + 2] = {
    BACKGROUND_COLOR,     // 背景底色
    bgt_rgb(225, 65, 60), // 1#盘(最小的盘子)的颜色
    bgt_rgb(240, 135, 45), bgt_rgb(240, 195, 55),
    bgt_rgb(155, 205, 70), bgt_rgb(70, 190, 105),
    bgt_rgb(55, 205, 175), bgt_rgb(65, 160, 235),
    bgt_rgb(85, 110, 235), bgt_rgb(155, 105, 225),
    bgt_rgb(230, 95, 185), // 10#盘(最大的盘子)的颜色
    bgt_rgb(92, 88, 82)    // 基座颜色（底盘+立柱）
}; // 0是底色，1-10是10个盘子的颜色，11是基座的颜色
