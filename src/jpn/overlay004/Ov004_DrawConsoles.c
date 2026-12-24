#include "../game/ov004_core.h"

#define SLIDE_SPEED 64

static inline void *GetMapRow(int row) {
    return (char *)G2S_GetBG2ScrPtr() + row * 64;
}

static inline void SetScroll(int x, int y) {
    REG_DB_BG2OFS = SCROLL_X(x) | SCROLL_Y(y);
}

/* The list slides to the right while this console waits. */
void Ov004_DrawConsoles(void) {
    ConnectScene *scene = &gOv004_Scene;
    int i;
    int row;

    for (i = 0; i < LIST_ROWS; i++) {
        Ov004_DrawConsole((scene->scroll - 8) / ROW_HEIGHT + i);
    }
    row = (((scene->scroll - 8) / ROW_HEIGHT + LIST_ROWS) * ROW_HEIGHT % 256) / 8;
    MIi_CpuClearFast(0, GetMapRow(row), 64);
    MIi_CpuClearFast(0, GetMapRow((row + 1) % 32), 64);
    Ov004_DrawRequest();
    SetScroll(-scene->slide, (scene->scroll - 32) & 0xff);
    if (scene->slide <= 256 && scene->rows >= 4) {
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 228, 34, 1, 8);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 229, 35, 1,
                         (scene->scrollBar.action == SCROLL_ARROW_UP) + 2);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 229, Ov000_GetThumbY(&scene->scrollBar),
                         1, (scene->scrollBar.action == SCROLL_THUMB) + 6);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 229, 170, 1,
                         (scene->scrollBar.action == SCROLL_ARROW_DOWN) + 4);
    }
    if (Wireless_GetState() == WIRELESS_WAITING) {
        if (scene->slide < 512) {
            scene->slide += SLIDE_SPEED;
        }
        if (scene->slide == 256) {
            Ov004_LoadConsolesButton(1);
        }
    } else {
        if (scene->slide > 0) {
            scene->slide -= SLIDE_SPEED;
        }
        if (scene->slide == 256) {
            Ov004_LoadConsolesButton(0);
        }
    }
    scene->lastPressedRow = scene->pressedRow;
}
