#include "../game/card_text.h"
#include <nitro/mi.h>
#include <runtime/stdio.h>

extern int data_020be9dc[];
extern char data_020c6c64[], data_020c6c70[], data_020c6c78[], data_020c6c84[];
extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern void Card_ReadGenres(int card, int *genres);
extern char *Card_GetAttributeName(int attribute);
extern char *Card_GetIconName(int icon);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern void CardText_LoadIconPicture(int icon);
extern void CardText_LoadAttributePicture(int attribute);
extern void CardText_LoadEffectPicture(int slot, int genre);

void CardText_DrawData(void) {
    char atkText[32];
    char defText[32];
    int bits[2];
    char *tiles;
    int i;
    int count;
    u16 *tile;

    {
        int kind = Card_GetAttribute(gCardText.id);
        u16 *icon = Layer_GetMap(gCardText.foreground) + 22 * 32;

        CardText_LoadAttributePicture(kind);
        icon[0] = 0x2107;
        icon[1] = 0x2108;
        icon[32] = 0x2109;
        icon[33] = 0x210a;
    }
    tiles = (char *)Layer_GetTiles(gCardText.foreground) + 0x1e60;
    MIi_CpuClearFast(0, tiles, 0x280);
    Text_InitArea(&gTextState, 10, 2);
    Text_DrawWithOutline(&gTextState, Card_GetAttributeName(Card_GetAttribute(gCardText.id)),
        tiles, 2, 2, 12);
    Text_WriteMap(&gTextState, Layer_GetMap(gCardText.foreground) + 22 * 32 + 2, 0xf3, 1);
    tiles = (char *)Layer_GetTiles(gCardText.foreground) + 0x1a20;
    MIi_CpuClearFast(0, tiles, 0x440);
    if (Card_IsMonster(gCardText.id) != 0) {
        int halfWidth;
        int def;
        int atk;
        u16 *map;

        halfWidth = gTextSettings.halfWidth;
        atk = Card_GetAttackOrUnknown(gCardText.id);
        def = Card_GetDefenceOrUnknown(gCardText.id);
        if (atk == 0xffff) {
            __memcpy(atkText, data_020c6c64, 9);
        } else {
            sprintf(atkText, data_020c6c70, atk);
        }
        if (def == 0xffff) {
            __memcpy(defText, data_020c6c78, 9);
        } else {
            sprintf(defText, data_020c6c84, def);
        }
        Text_InitArea(&gTextState, 17, 2);
        Text_SetSpacing(&gTextState, 8, 0);
        gTextSettings.halfWidth = 1;
        Text_DrawWithOutline(&gTextState, atkText, tiles, 1, 2, 12);
        Text_DrawWithOutline(&gTextState, defText, tiles, 71, 2, 12);
        gTextSettings.halfWidth = halfWidth;
        map = Layer_GetMap(gCardText.foreground) + 22 * 32 + 14;
        Text_WriteMap(&gTextState, map, 0xd1, 1);
    } else {
        int kind = Card_GetIcon(gCardText.id);
        u16 *icon = Layer_GetMap(gCardText.foreground) + 22 * 32 + 14;
        char *text;
        u16 *map;

        CardText_LoadIconPicture(kind);
        icon[0] = 0x310b;
        icon[1] = 0x310c;
        icon[32] = 0x310d;
        icon[33] = 0x310e;
        Text_InitArea(&gTextState, 15, 2);
        text = Card_GetIconName(kind);
        Text_DrawWithOutline(&gTextState, text, tiles, 2, 2, 12);
        map = Layer_GetMap(gCardText.foreground) + 22 * 32 + 16;
        Text_WriteMap(&gTextState, map, 0xd1, 1);
    }
    /* Display at most six genre icons in the order given by the table. */
    tile = Layer_GetMap(gCardText.foreground) + 20 * 32;
    Card_ReadGenres(gCardText.id, bits);
    {
        u16 entry;
        int firstTile;

        count = 0;
        firstTile = 0x10f;
        for (i = 0; i < 34; i++) {
            int genre = data_020be9dc[i];

            if (((unsigned int)bits[genre / 32] >> (genre & 31)) & 1) {
                entry = firstTile | ((count + 6) << 12);
                CardText_LoadEffectPicture(count, genre);
                tile[0] = entry;
                tile[1] = entry + 1;
                tile[32] = entry + 2;
                tile[33] = entry + 3;
                count++;
                tile += 2;
                firstTile += 4;
                if (count >= 6) {
                    break;
                }
            }
        }
    }
    for (; count < 6; count++) {
        tile[0] = tile[1] = 0;
        tile[32] = tile[33] = 0;
        tile += 2;
    }
}
