/* The bar of the upper screen: the time of the day, how much of it the chosen path takes, and the
 * day of the week. */
#include "../game/ov011_core.h"

/* FRAME_RUNNING lets the animation run. */
void Ov011_AddBarSprites(int animation, int frame, int priority, int order, int *position) {
    CellAnimation *sprite = data_ov000_021c74ec[animation];

    if (frame != FRAME_RUNNING) {
        CellAnimation_SetFrame(sprite, frame);
    }
    SpriteList_AddCell(ENGINE_SUB, sprite->cell, position, 0, 0, 0, order, priority, 0x1c000, 0x600, 0,
        0);
    if (frame != FRAME_RUNNING) {
        return;
    }
    CellAnimation_SetActive(sprite, 1);
    NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
}

#define BAR_X 56
#define BAR_WIDTH 168
#define BAR_POSITION(time) ((((time) * BAR_WIDTH) >> 8) + BAR_X)

/* Fills the bar from one time to another, in pieces of 8 pixels and one shorter piece, and puts a
 * mark at each of its two ends. */
void Ov011_DrawTimeBar(int from, int to) {
    int position[2];
    int start = BAR_POSITION(from);
    int end;
    int count;
    int rest;
    int i;
    int y;

    if (to >= from) {
        from = to;
    }
    end = BAR_POSITION(from);
    count = (end - start) >> 3;
    rest = (end - start) & 7;
    y = Ov011_GetBarY();
    for (i = 0; i < count; i++) {
        position[0] = FX(start + i * 8);
        position[1] = y + (u32)FX(8);           /* unsigned to match */
        Ov011_AddBarSprites(ANIMATION_BAR, 7, 0, 16, position);
    }
    if (rest != 0) {
        position[0] = FX(start + count * 8);
        position[1] = y + FX(8);
        Ov011_AddBarSprites(ANIMATION_BAR, rest - 1, 0, 16, position);
    }
    position[0] = FX(end - 3);
    position[1] = y;
    Ov011_AddBarSprites(ANIMATION_BAR_END, FRAME_RUNNING, 0, 16, position);
    position[0] = FX(start - 3);
    position[1] = y;
    Ov011_AddBarSprites(ANIMATION_BAR_START, FRAME_RUNNING, 0, 16, position);
}

/* How much of the day a way takes. A day has 255 parts: 2048 pixels in an area, 3 * 1024 on the
 * island. */
int Ov011_GetWalkingTime(int distance, int view) {
    int divisor = 1;

    if (view == VIEW_ISLAND) {
        divisor = 3;
    }
    return distance * TIME_END_OF_DAY / (0x400 << ((view == VIEW_AREA) + 12)) / divisor;
}

int Ov011_GetPathTime(void) {
    return Ov011_GetWalkingTime(Ov011_GetPathLength(), data_ov011_021d3f20.work.view);
}

/* Moves the time on by what the path takes, if there is one. */
void Ov011_SpendPathTime(void) {
    if (Ov011_HasPath() == 0) {
        return;
    }
    SysWork_AddTime(Ov011_GetPathTime());
}

/* Shows the time now and at the end of the path; while the player walks, the start moves on. */
void Ov011_UpdateTimeBar(void) {
    MapWork *map = &gOv011_Map;
    int pathTime = Ov011_GetPathTime();
    int start = SysWork_GetTime();
    int end = start + pathTime;

    if (end > TIME_END_OF_DAY) {
        end = TIME_END_OF_DAY;
    }
    if (Ov011_IsNotWalking() == 0) {
        Ov011_DrawTimeBar(start + (map->pathTime * (end - start)) / PATH_END, end);
        return;
    }
    switch (map->view) {
    case VIEW_ISLAND:
        if (map->area == map->playerArea) {
            end = start;
        }
        break;
    case VIEW_AREA:
        if (Ov011_HasPath() == 0) {
            end = start;
        }
        break;
    }
    Ov011_DrawTimeBar(start, end);
}

void Ov011_DrawWeekday(void) {
    CellAnimation *sprite = gOv011_WeekdaySprites[SysWork_GetWeekday()];
    int position[2];

    position[0] = 0;
    position[1] = Ov011_GetBarY();
    CellAnimation_SetActive(sprite, 1);
    SpriteList_AddCell(ENGINE_SUB, sprite->cell, position, 0, 0, 0, 16, 0, 0x1d680, 0x40, 0, 0);
    NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
}
