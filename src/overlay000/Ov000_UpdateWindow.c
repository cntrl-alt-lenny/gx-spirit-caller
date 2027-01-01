/* One frame of the window: the menu, then opening, the text, or closing. */
#include <nitro/mi.h>
#include <nnsys/g2d.h>

#include "game/ov000_story.h"

/* The window comes up over 64 pixels, faster at first; 255 is open. */
static inline void MoveWindow(int time) {
    int x, y;

    Ov000_SetBlendWeights(SCREEN_SUB, 14, 2);
    Ov000_AddBlendPlanes(SCREEN_SUB, PLANE_BG2, PLANES_AND_BACKDROP & ~(PLANE_BG2 | PLANE_BG3));
    Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG2);
    x = time >> 1;
    y = ((x * 128 - x * x / 2) * 64) / 8192 - 64;
    REG_DB_BG2OFS = SCROLL_Y(y);
    REG_DB_BG3OFS = SCROLL_Y(y);
}

void Ov000_UpdateWindow(void) {
    StoryWindow *window = &gOv000_Story_Window;
    int phase = gOv000_Story.window.phase;
    int time;

    Ov000_UpdateMenu();
    switch (phase) {
    case WINDOW_OPENS:
        time = window->timer + 16;
        if (time > 255) {
            time = 255;
        } else if (time < 0) {
            time = 0;
        }
        MoveWindow(time);
        window->timer = (u8)time;
        if (time == 255) {
            window->timer = 0;
            phase++;
        } else if (time == 0) {
            Ov000_HidePlanes(SCREEN_SUB, PLANE_BG2 | PLANE_BG3);
            phase = WINDOW_CLOSED;
        }
        break;
    case WINDOW_BAR_OPENS:
        time = window->timer + 32;
        if (time > 255) {
            phase++;
            time = 255;
        }
        if (!window->noBar) {
            window->barHeight = time * 4 / 255;
        }
        window->timer = (u8)time;
        break;
    case WINDOW_BAR_CLOSES:
        phase++;
        window->timer = 0;
        /* fall through */
    case WINDOW_BAR_CLOSING:
        time = window->timer + 32;
        if (time > 255) {
            phase++;
            time = 255;
        }
        if (!window->noBar) {
            window->barHeight = 4 - time * 4 / 255;
        }
        window->timer = (u8)time;
        break;
    case WINDOW_CLOSES:
        time = window->timer - 16;
        if (time < 0) {
            time = 0;
        }
        MoveWindow(time);
        window->timer = (u8)time;
        if (time == 0) {
            Ov000_HidePlanes(SCREEN_SUB, PLANE_BG2 | PLANE_BG3);
            phase = WINDOW_CLOSED;
        }
        break;
    case WINDOW_OPEN:
        {
            int wave = window->wave;
            if (wave) {
                u32 offset;
                wave -= window->waveStep;
                if (wave < 0) {
                    wave = 0;
                }
                offset = (window->waveWidth * wave / 255U * SINE((u16)(wave * 0x7fff8 / 255)))
                    >> 12;
                REG_DB_BG2OFS = offset & 0x1ff;
                REG_DB_BG3OFS = offset & 0x1ff;
                window->wave = wave;
            }
        }
        if (window->open) {
            Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG2 | PLANE_BG3);
        } else {
            Ov000_HidePlanes(SCREEN_SUB, PLANE_BG2 | PLANE_BG3);
        }

        /* From here on `time` is: there are more letters to draw. */
        Text_UpdateTyping(&window->textState);
        if (!Text_IsFull(&window->textState) && !Text_IsFinished(&window->textState)) {
            window->textRuns = 1;
        } else {
            window->textRuns = 0;
        }
        time = !Text_IsFull(&window->textState) && !Text_IsFinished(&window->textState);
        if (!time) {
            window->hurry = 0;
            Text_SetDelay(&window->textState,
                gSave.language == LANGUAGE_JAPANESE ? 5 : 2);
        }
        Ov000_ReadTextKeys();
        if (window->hurry) {
            if (time) {
                Text_SetDelay(&window->textState, 0);
            } else if (!Text_IsFinished(&window->textState)) {
                /* The window is full: the next part begins at the top again. */
                MIi_CpuClearFast(0, window->textState.tiles, 0x1880);
                window->textState.cursor = 0;
                window->textState.y = window->textState.startY;
            }
        } else if (window->textState.delay) {
            Text_SetDelay(&window->textState, 5);
        }
        if (window->style != WINDOW_CENTRED) {
            if ((window->waitsForKey
                    && (Text_IsFull(&window->textState) || Text_IsFinished(&window->textState)))
                || window->fingerShown) {
                CellAnimation *icon = window->icons[window->fingerShown ? ICON_FINGER : ICON_TOUCH];
                Point position;
                position.x = FX(231);
                position.y = FX(168);
                NNS_G2dTickCellAnimation(icon, FX(1));
                SpriteList_AddAnimation(ENGINE_SUB, icon, &position.x, 0, 0, 0, 17, 0, 0x1c000, 0x600, 0, 0);
            }
        }
        break;
    }
    window->phase = (u8)phase;
}
