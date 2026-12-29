#include "../game/ov004_strings.h"
#include "../game/card_text.h"

#include "ov004_card.h"

/* Card 0 is none: then the upper screen says "Wireless Connection". */
void Ov004_ShowCard(int card) {
    int isShown = card != 0;

    if (isShown != CardText_GetState()->visible) {
        CardText_SetVisible(isShown);
        if (isShown == 0) {
            char *text;
            char *tiles;
            int width;

            Text_SetWidthModeForLanguage(gSave.language);
            Text_InitArea(&gTextState, 32, 2);
            text = GameText_Get(TEXT_CONNECTION);
            tiles = G2_GetBG1CharPtr();
            MIi_CpuClearFast(0, G2_GetBG1ScrPtr(), 24 * 64);
            MIi_CpuClearFast(0, tiles + 17 * TILE_SIZE, 64 * TILE_SIZE);
            width = Text_GetWidth(text, 12);
            Text_Draw(&gTextState, text, tiles + 17 * TILE_SIZE, 128 - width / 2, 4, 12);
            Text_WriteMap(&gTextState, (u16 *)G2_GetBG1ScrPtr() + MAP_AT(0, 19), 17, 15);
        }
        {
            u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

            REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG1);
        }
    }
    if (CardText_GetState()->visible == 0) {
        return;
    }
    if (card != CardText_GetState()->id) {
        char path[0x20];
        ScriptLoadRequest request;

        OS_SPrintf(path, gOv004_PathCard128, card);
        Fill32(0, &request, sizeof(request));
        strcpy(request.name, path);
        request.texture = CARD_TEXTURE;
        request.palette = CARD_PALETTE;
        LoadQueue_AddOrReplace(&request);
    }
    CardText_SetCard(card);
}
