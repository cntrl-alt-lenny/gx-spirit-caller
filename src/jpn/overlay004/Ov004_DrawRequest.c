#include "../game/ov004_strings.h"
#include "../game/ov004_core.h"

#define REQUEST_PORTRAIT 1                  /* it uses the picture of the second row */

/* The window that says who asks for a connection, with two buttons. */
void Ov004_DrawRequest(void) {
    ConnectScene *scene = &gOv004_Scene;
    char path[32];
    GraphicsLoadRequest portrait;
    Sprite sprite;
    void *file;
    int i;

    if (scene->slide <= 256) {
        return;
    }
    if (scene->isOpponentKnown != 0) {
        if (scene->requestFrames == 0) {
            MIi_CpuCopyFast(scene->windowMap, (char *)G2S_GetBG2ScrPtr() + REQUEST_MAP,
                            REQUEST_MAP_SIZE);
            Text_SetWidthModeForLanguage(gSharedState.nameLanguages[1]);
            Ov004_LoadConsolesText(2, gSharedState_Player1Name, 128);
            OS_SPrintf(path, gOv004_PathEditN, PORTRAIT((int)gSharedState.opponentLooks));
            file = File_Load(path, 4, 0);
            GraphicsLoad_Init(&portrait);
            portrait.file = file;
            portrait.layer = LAYER_DB_OBJ;
            portrait.tileOffset = PORTRAIT_PICTURES + REQUEST_PORTRAIT * PORTRAIT_SIZE;
            portrait.useExtendedPalette = 1;
            portrait.paletteOffset = -1;
            GraphicsLoad_Run(&portrait);
            Memory_Free(file);
            Text_SetWidthModeForLanguage(gSave.language);
            for (i = 0; i < 2; i++) {
                Ov004_LoadConsolesText(i + 3, GameText_Get(i + TEXT_REQUEST_BUTTONS), 128);
            }
        }
        sprite.attr01 =
            ATTR01_X(scene->slide + 23) | (ATTR01_Y(129 - scene->scroll) | ATTR01_PORTRAIT);
        sprite.attr2 = ATTR2_PALETTE(2) | ATTR2_PRIORITY(2) |
                       (PORTRAIT_PICTURES + REQUEST_PORTRAIT * PORTRAIT_SIZE) / 128;
        *SpriteList_Add(ENGINE_SUB, 0) = sprite;
        Ov004_DrawConsolesText(78, 129 - scene->scroll, 2, 2, 128);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 9, 99 - scene->scroll, 3,
                         (scene->requestPressed == 1 ? 1 : 0) + 15);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 117, 99 - scene->scroll, 3,
                         (scene->requestPressed == 2 ? 1 : 0) + 15);
        Ov004_DrawConsolesText(-4, 104 - scene->scroll, 3, 3, 128);
        Ov004_DrawConsolesText(104, 104 - scene->scroll, 4, 3, 128);
        if (scene->cursor == 0) {
            Ov004_DrawConsolesCursor(9, 99 - scene->scroll, 103, 24);
        } else if (scene->cursor == 1) {
            Ov004_DrawConsolesCursor(117, 99 - scene->scroll, 103, 24);
        }
        if (scene->requestFrames < 5) {
            scene->requestFrames++;
        }
    } else if (scene->requestFrames > 0) {
        if (--scene->requestFrames == 0) {
            MIi_CpuClearFast(0, (char *)G2S_GetBG2ScrPtr() + REQUEST_MAP, REQUEST_MAP_SIZE);
        }
    }
    scene->scroll = 0;
}
