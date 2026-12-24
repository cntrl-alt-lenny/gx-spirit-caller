/* What part of the island or the area the lower screen shows. In an area it follows the target,
 * the player on the way, or the pen at the edges of the screen. */
#include "../game/ov011_core.h"

/* Scrolls the picture, and in an area the highlight with it. */
void Ov011_ScrollBackgrounds(void) {
    int x = data_ov011_021d3f20.work.scroll.x;
    int y = data_ov011_021d3f20.work.scroll.y >> 12;

    if (data_ov011_021d3f20.work.view == VIEW_AREA) {
        REG_BG0OFS = SCROLL_X(x >> 12) | SCROLL_Y(y);
    }
    REG_BG1OFS = SCROLL_X(x >> 12) | SCROLL_Y(y);
}

/* Keeps the scrolling of the island when an area opens, and takes it back later. */
void Ov011_KeepIslandScroll(void) {
    MapWork *map = &gOv011_Map;

    switch (data_ov011_021d3f20.work.view) {
    case VIEW_ISLAND:
        map->scroll = map->islandScroll;
        break;
    case VIEW_AREA:
        map->islandScroll = map->scroll;
        break;
    }
}

/* Keeps the screen inside the picture, and out of the closed part of the North. */
void Ov011_LimitScroll(void) {
    MapWork *map = &gOv011_Map;
    int width, height, minX, minY;
    int area;

    if (data_ov011_021d3f20.work.view == VIEW_ISLAND) {
        area = 0;
    } else {
        area = map->area;
    }
    minX = 0;
    minY = minX;
    width = AREA_WIDTH(area) << 3;
    height = AREA_HEIGHT(area) << 3;
    if (map->view == VIEW_AREA && map->area == AREA_NORTH) {
        if (!SYSTEM_WORK()->northOpen) {
            minY = NORTH_LIMIT;
        } else {
            minX = minY;                        /* changes nothing, but has to be here to match */
        }
    }
    if (map->scroll.x > FX(width - SCREEN_WIDTH)) {
        map->scroll.x = FX(width - SCREEN_WIDTH);
    } else if (map->scroll.x < FX(minX)) {
        map->scroll.x = FX(minX);
    }
    if (map->scroll.y > FX(height - SCREEN_HEIGHT)) {
        map->scroll.y = FX(height - SCREEN_HEIGHT);
    } else if (map->scroll.y < FX(minY)) {
        map->scroll.y = FX(minY);
    }
}

/* Moves the target to the middle of what the radar has found; returns 1 if it was not there. */
int Ov011_SnapTargetToSlot(void) {
    MapWork *map = &gOv011_Map;
    int x, y;

    if (data_ov011_021d3f20.work.signal == SIGNAL_FOUND) {
        Ov011_GetSlotPosition(map->targetSlot, &x, &y);
        if (map->targetX != x || map->targetY != y) {
            map->targetX = x;
            map->targetY = y;
            Ov011_ScrollToTarget();
            map->freeScroll = 0;
            return 1;
        }
    }
    return 0;
}

#define EDGE 32                     /* pixels: the pen scrolls there, up to 4 pixels a frame */

/* One frame. The pen sets the target; when it is lifted the screen moves to the target or to what
 * the radar has found. After that, and on a walk, the screen slides there by itself. */
void Ov011_UpdateScroll(void) {
    MapWork *map = &gOv011_Map;
    int x, y, slotX, slotY;
    int timer, angle, scale;

    if (Ov011_IsPenLifted() != 0 && Ov011_GetTouchedButton() == 0 && map->step == STEP_READY) {
        if (map->view != VIEW_AREA) {
            return;
        }
        if (map->signal == SIGNAL_FOUND) {
            Ov011_GetSlotPosition(map->targetSlot, &slotX, &slotY);
            map->targetX = slotX;
            map->targetY = slotY;
        } else {
            Touch_GetPoint(&x, &y);
            map->targetX = FX(x) + map->scroll.x;
            map->targetY = FX(y) + map->scroll.y;
        }
        Ov011_ScrollToTarget();
        map->freeScroll = 0;
    } else if (Ov011_IsPenDown() != 0 && Ov011_GetTouchedButton() == 0
            && map->step == STEP_READY) {
        Touch_GetPoint(&x, &y);
        if (x >= SCREEN_WIDTH - EDGE && x < SCREEN_WIDTH) {
            map->scroll.x += FX(4) - ((SCREEN_WIDTH - x) << 14) / EDGE;
        } else if (x >= 0 && x < EDGE) {
            map->scroll.x -= FX(4) - (x << 14) / EDGE;
        }
        if (y >= SCREEN_HEIGHT - EDGE && y < SCREEN_HEIGHT) {
            map->scroll.y += FX(4) - ((SCREEN_HEIGHT - y) << 14) / EDGE;
        } else if (y >= 0 && y < EDGE) {
            map->scroll.y -= FX(4) - (y << 14) / EDGE;
        }
        Ov011_LimitScroll();
        if (map->view != VIEW_AREA) {
            return;
        }
        map->targetX = FX(x) + map->scroll.x;
        map->targetY = FX(y) + map->scroll.y;
    } else {
        if (map->playerScrollTimer != 0 || Ov011_IsNotWalking() == 0) {
            timer = map->playerScrollTimer - 4;
            if (timer < 0) {
                timer = 0;
            }
            scale = ((255 - timer) << 14) / 255;
            scale = 0x1000 - SINE(scale);
            map->scroll.x = map->playerX
                + (int)(((long long)map->scrollDistanceX * scale + 0x800) >> 12) - HALF_WIDTH;
            map->scroll.y = map->playerY
                + (int)(((long long)map->scrollDistanceY * scale + 0x800) >> 12) - HALF_HEIGHT;
            map->playerScrollTimer = timer;
        } else if (map->targetScrollTimer != 0) {
            timer = map->targetScrollTimer - 4;
            if (timer < 0) {
                timer = 0;
            }
            scale = ((255 - timer) << 14) / 255;
            scale = 0x1000 - SINE(scale);
            map->scroll.x = map->targetX
                + (int)(((long long)map->scrollDistanceX * scale + 0x800) >> 12) - HALF_WIDTH;
            map->scroll.y = map->targetY
                + (int)(((long long)map->scrollDistanceY * scale + 0x800) >> 12) - HALF_HEIGHT;
            map->targetScrollTimer = timer;
        } else {
            switch (map->freeScroll) {
            case 0:
                if (map->view == VIEW_AREA) {
                    map->scroll.x = map->targetX - HALF_WIDTH;
                    map->scroll.y = map->targetY - HALF_HEIGHT;
                }
                break;
            }
        }
        Ov011_LimitScroll();
    }
}

/* Lets the screen slide to the target. */
void Ov011_ScrollToTarget(void) {
    MapScene *scene = &data_ov011_021d3f20;

    scene->work.targetScrollTimer = 255;
    scene->work.scrollDistanceX = scene->work.scroll.x - scene->work.targetX + HALF_WIDTH;
    scene->work.scrollDistanceY = scene->work.scroll.y - scene->work.targetY + HALF_HEIGHT;
    scene->work.playerScrollTimer = 0;
}

/* Puts the target into the middle of the screen at once. */
void Ov011_CentreOnTarget(void) {
    data_ov011_021d3f20.work.scroll.x = data_ov011_021d3f20.work.targetX - HALF_WIDTH;
    data_ov011_021d3f20.work.scroll.y = data_ov011_021d3f20.work.targetY - HALF_HEIGHT;
    Ov011_LimitScroll();
    Ov011_ScrollBackgrounds();
    data_ov011_021d3f20.work.playerScrollTimer = 0;
}

/* Lets the screen slide to the player, and stay there. */
void Ov011_ScrollToPlayer(void) {
    data_ov011_021d3f20.work.playerScrollTimer = 255;
    data_ov011_021d3f20.work.scrollDistanceX = data_ov011_021d3f20.work.scroll.x
        - data_ov011_021d3f20.work.playerX + HALF_WIDTH;
    data_ov011_021d3f20.work.scrollDistanceY = data_ov011_021d3f20.work.scroll.y
        - data_ov011_021d3f20.work.playerY + HALF_HEIGHT;
    data_ov011_021d3f20.work.targetScrollTimer = 0;
    data_ov011_021d3f20.work.freeScroll = 1;
}

/* Puts the player into the middle of the screen, without a look at the edges of the picture. */
void Ov011_CentreOnPlayer(void) {
    data_ov011_021d3f20.work.scroll.x = data_ov011_021d3f20.work.playerX - HALF_WIDTH;
    data_ov011_021d3f20.work.scroll.y = data_ov011_021d3f20.work.playerY - HALF_HEIGHT;
}
