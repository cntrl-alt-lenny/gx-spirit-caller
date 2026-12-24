/* One frame of a portrait: its animations, and its way to another place, which ends slowly. */
#include <nnsys/g2d.h>

#include "../game/ov000_story.h"

void Ov000_UpdatePortrait(Portrait *portrait) {
    int i;
    CellAnimation **sprite;
    int moves;
    int length;
    int time;
    int sine;

    if (!portrait->animated) {
        return;
    }
    sprite = &portrait->sprites[portrait->expression * PARTS];
    for (i = 0; i < PARTS; i++, sprite++) {
        moves = 1;
        switch (i) {
        case PART_EYES:
            moves = portrait->blinking;
            break;
        case PART_MOUTH:
            moves = portrait->talking;
            break;
        }
        if (moves) {
            if (CellAnimation_IsPlaying(*sprite) == 0) {
                CellAnimation_SetFrame(*sprite, 0);
                CellAnimation_SetActive(*sprite, 1);
            } else {
                NNS_G2dTickCellAnimation(*sprite, FX(1));
            }
        } else {
            CellAnimation_SetFrame(*sprite, 0);
        }
    }

    length = portrait->moveLength;
    time = portrait->moveTime;
    if (time == length) {
        return;
    }
    time++;
    portrait->moveTime = (u8)time;
    sine = SINE((time << 14) / length);
    portrait->x = portrait->startX + FX_MUL(portrait->deltaX, sine);
    portrait->y = portrait->startY + FX_MUL(portrait->deltaY, sine);
}
