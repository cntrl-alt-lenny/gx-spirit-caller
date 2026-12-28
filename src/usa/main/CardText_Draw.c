#include "../game/card_text.h"
#include <runtime/stdio.h>

extern TextState gCardTextTextState;
extern char gCardUnknownTypeName[], gCardTextTypeLineFormat[];
extern void *Card_ReadText(int card);
extern char *DialogText_Get(int index);
extern char *Card_GetTypeName(int type);
extern char *Card_GetKindName(int kind);
extern u32 Card_GetType(int id);
extern u32 Card_GetKind(int id);
extern int Link_GetSignalStrength(void);

/* The background holds the scrolling name and the link indicator. The foreground
 * adds the card details, with one more line of description drawn each frame. */
int CardText_Draw(void) {
    char heading[64];
    char *tiles;

    if (gCardText.visible == 0) {
        return 0;
    }
    if (Link_GetKind() != 0) {
        u16 *map = Layer_GetMap(gCardText.background);
        int tile = ((Link_GetSignalStrength() << 2) + 1) | 0x5000;

        map[30] = tile;
        map[31] = tile + 1;
        map[62] = tile + 2;
        map[63] = tile + 3;
    }
    if (gCardText.hasCard == 0) {
        if (Layer_IsOnSubEngine(gCardText.background) != 0) {
            u32 old = REG_DB_DISPCNT & 0x1f00;
            int planes = Layer_GetPlaneBit(gCardText.background);
            int details = Layer_GetPlaneBit(gCardText.foreground);

            planes |= ~details & (old >> 8);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
        } else {
            u32 old = REG_DISPCNT & 0x1f00;
            int planes = Layer_GetPlaneBit(gCardText.background);
            int details = Layer_GetPlaneBit(gCardText.foreground);

            planes |= ~details & (old >> 8);
            REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (planes << 8);
        }
        return 0;
    }
    if (Layer_IsOnSubEngine(gCardText.background) != 0) {
        u32 old = REG_DB_DISPCNT & 0x1f00;
        int planes = Layer_GetPlaneBit(gCardText.background);
        int details = Layer_GetPlaneBit(gCardText.foreground);

        planes = planes | details;
        planes |= old >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
    } else {
        u32 old = REG_DISPCNT & 0x1f00;
        int planes = Layer_GetPlaneBit(gCardText.background);
        int details = Layer_GetPlaneBit(gCardText.foreground);

        planes = planes | details;
        planes |= old >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (planes << 8);
    }
    if (gCardText.nameWidth > gCardText.availableWidth) {
        int end = gCardText.nameWidth;
        int y, x, tile, offset;

        if (gCardText.scroll <= end) {
            end = gCardText.scroll;
        }
        end = end - gCardText.availableWidth + 7;
        if (end < 0) {
            end = 0;
        }
        tile = end / 8 + 17;
        for (y = 0, offset = 0; y < 3; y++) {
            for (x = 0; x < gCardText.availableWidth / 8; x++) {
                (Layer_GetMap(gCardText.background) + offset)[x] = x + tile;
            }
            tile += 64;
            offset += 32;
        }
    }
    tiles = (char *)Layer_GetTiles(gCardText.foreground) + 0x4e0;
    switch (gCardText.phase) {
    case PAGE_WAIT:
        gCardText.phase++;
        break;
    case PAGE_PREPARE: {
        char *rest;

        if (gCardText.hasMore != 0 && *(rest = gCardText.description.rest) != 0) {
            Text_InitArea(&gCardTextTextState, 19, 19);
            gCardText.description.y = 4;
            gCardText.description.flags |= TEXT_ONE_LINE;
            gCardText.description.rest = rest;
        } else {
            Text_InitArea(&gCardTextTextState, 19, 19);
            gCardText.description.y = 4;
            if (Card_IsMonster(gCardText.id) != 0) {
                u32 type = Card_GetType(gCardText.id);
                u32 kind = Card_GetKind(gCardText.id);
                char *typeName, *prefix, *kindName;

                if (type == 0) {
                    typeName = gCardUnknownTypeName;
                } else {
                    typeName = Card_GetTypeName(type);
                }
                prefix = DialogText_Get(525);
                kindName = Card_GetKindName(kind);
                sprintf(heading, gCardTextTypeLineFormat, prefix, typeName, kindName, DialogText_Get(526));
                Text_DrawWithOutline(&gCardTextTextState, heading, tiles + 0x2000, 2, 4, 12);
            }
            gCardText.description.flags |= TEXT_ONE_LINE;
            gCardText.description.rest = Card_ReadText(gCardText.id);
        }
        Text_WriteMap(&gCardTextTextState, Layer_GetMap(gCardText.foreground) + 3 * 32 + 12, 0x127, 1);
        gCardText.phase++;
        break;
    }
    case PAGE_DRAW:
        Text_DrawWithOutline(&gCardTextTextState, gCardText.description.rest, tiles + 0x2000,
            2, gCardText.description.y, 12);
        if (Text_IsFinished(&gCardTextTextState) != 0) {
            gCardText.phase = PAGE_IDLE;
        } else if ((u32)gCardText.description.y > 140) {
            gCardText.hasMore = 1;
            gCardText.phase = PAGE_IDLE;
        }
        break;
    }
    CardText_DrawPageIndicator(gCardText.hasMore);
    return 1;
}
