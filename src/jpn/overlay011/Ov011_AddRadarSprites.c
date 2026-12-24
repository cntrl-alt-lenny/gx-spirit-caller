/* The radar: a ring around the target that changes its colour near a hidden duelist, an arrow that
 * points there, and a sound that gets higher. */
#include "../game/ov011_core.h"

/* mode: as for SpriteList_AddAnimation. matrix is not used. FRAME_RUNNING lets the animation run. */
void Ov011_AddRadarSprites(int animation, int frame, int priority, int order, int *position,
        int mode, int *matrix) {
    CellAnimation *sprite = gOv011_RadarSprites[animation];

    if (frame != FRAME_RUNNING) {
        CellAnimation_SetFrame(sprite, frame);
    }
    SpriteList_AddAnimation(ENGINE_MAIN, sprite, position, 0, 0, 0, order, priority, 0x4000, 0x60, mode, 0);
    if (frame != FRAME_RUNNING) {
        return;
    }
    CellAnimation_SetActive(sprite, 1);
    NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
}

void Ov011_SetTarget(int x, int y) {
    data_ov011_021d3f20.work.targetX = x;
    data_ov011_021d3f20.work.targetY = y;
}

static inline void stopSearchSound(void) {
    MapWork *map = &gOv011_Map;

    if (data_ov011_021d3f20.work.searchSound) {
        Sound_FadeOut(SOUND_SEARCH, 0);
        map->searchSound = 0;
    }
    map->unk244 = 0;
}

/* Finds what is nearest to the target and sets the signal. A duelist appears after SEARCH_FRAMES
 * frames with the target close by. */
void Ov011_UpdateRadar(void) {
    int slot, x, y;
    int distance;
    MapWork *map = &gOv011_Map;

    distance = Ov011_FindNearestSlot(gOv011_Target, &slot);
    if (slot != 0) {
        Ov011_GetSlotPosition(slot, &x, &y);
        map->targetAngle = FX_Atan2Idx(y - map->targetY, x - map->targetX);
        map->targetDistance = distance >> 12;
        map->targetSlot = slot;
        if (Ov011_GetSlotKind(slot) == SLOT_PLACE) {
            if (map->touchedPlace == 0) {
                map->signal = SIGNAL_NONE;
            } else {
                map->signal = SIGNAL_FOUND;
            }
        } else if (Ov011_IsPersonFound(slot) != 0) {
            if (map->targetDistance > FOUND_DISTANCE) {
                map->signal = SIGNAL_NONE;
            } else {
                map->signal = SIGNAL_FOUND;
            }
        } else {
            map->signal = SIGNAL_FOUND;
            if (map->targetDistance > WEAK_DISTANCE) {
                map->signal = SIGNAL_NONE;
                map->searchTimer = 0;
            } else if (map->targetDistance > STRONG_DISTANCE) {
                map->signal = SIGNAL_WEAK;
                map->searchTimer = 0;
            } else if (map->targetDistance > FOUND_DISTANCE) {
                map->signal = SIGNAL_STRONG;
                map->searchTimer = 0;
            } else {
                map->searchTimer++;
                if (map->searchTimer >= SEARCH_FRAMES) {
                    Ov011_SetPersonFound(slot, 1);
                    map->searchTimer = 0;
                }
            }
        }
    }
    switch (map->signal) {
    case SIGNAL_WEAK:
    case SIGNAL_STRONG:
        if (map->storyFollows) {
            return;
        }
        if (SysWork_GetNextScene() != 0) {
            return;
        }
        if (Ov011_IsScriptOver() == 0) {
            return;
        }
        if (Sound_GetStatus(SOUND_SEARCH) != 0) {
            return;
        }
        PLAY_SOUND(SOUND_SEARCH);
        Sound_SetPitch(SOUND_SEARCH, 0x400 - (map->targetDistance << 10) / WEAK_DISTANCE, 1, 0);
        map->searchSound = 1;
        break;
    case SIGNAL_NONE:
    case SIGNAL_FOUND:
        stopSearchSound();
        break;
    }
}

static inline int absolute(int number) {
    return number >= 0 ? number : -number;
}

#define ARROW_ACCELERATION 0x4000
#define ARROW_DISTANCE 25           /* pixels, from the target */

/* Draws the ring and, with a signal, the arrow. The arrow swings to its angle like a needle. */
void Ov011_DrawRadar(void) {
    MapWork *map = &gOv011_Map;
    int matrix[4];
    int difference, speed;
    Point position = *(Point *)&data_ov011_021d3f20.work.targetX;
    u32 signal = data_ov011_021d3f20.work.signal;

    position.x -= data_ov011_021d3f20.work.scroll.x;
    position.y -= data_ov011_021d3f20.work.scroll.y;
    Ov011_AddRadarSprites(signal, FRAME_RUNNING, 2, 26, &position.x, 0, 0);
    if (signal - SIGNAL_WEAK > SIGNAL_STRONG - SIGNAL_WEAK) {
        return;
    }
    difference = map->targetAngle - map->arrowAngle;
    speed = map->arrowSpeed;
    if (absolute(difference) < 0x8000) {
        if (difference > 0) {
            if (speed == 0) {
                speed += (absolute(difference) << 21) / 0x7fff;
            }
            speed += ARROW_ACCELERATION;
        } else {
            speed -= ARROW_ACCELERATION;
        }
    } else {
        if (difference > 0) {
            if (speed == 0) {
                speed -= (absolute(difference) << 21) / 0x7fff;
            }
            speed -= ARROW_ACCELERATION;
        } else {
            speed += ARROW_ACCELERATION;
        }
    }
    map->arrowAngle += speed >> 12;
    if (absolute(difference) < absolute(speed >> 12)) {
        map->arrowSpeed = speed >> 1;
    } else {
        map->arrowSpeed = speed;
    }
    SpriteList_SetAffine(ENGINE_MAIN, 0, 0x1000, 0x1000, (u16)(map->arrowAngle + 0x4000), matrix);
    position.x += COSINE((u16)map->arrowAngle) * ARROW_DISTANCE;
    position.y += SINE((u16)map->arrowAngle) * ARROW_DISTANCE;
    Ov011_AddRadarSprites(ANIMATION_ARROW, FRAME_RUNNING, 2, 26, &position.x, 0x2000, matrix);
}
