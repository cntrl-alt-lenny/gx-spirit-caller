#include "../game/card_text.h"
#include <nitro/mi.h>
#include <runtime/stdio.h>

/* The first tiles of the two texts, in the foreground layer. */
#define ATTRIBUTE_TEXT_TILE 0xf3
#define STATS_TEXT_TILE 0xd1
#define UNKNOWN_STAT 0xffff
#define GENRE_COUNT 34
#define GENRE_ICONS 6

extern int gCardGenreDisplayOrder[];             /* the order of the genres */
extern char gCardTextUnknownAtk[];            /* "ATK/   ?" */
extern char gCardAttackFormat[];            /* "ATK/%4d" */
extern char gCardUnknownDefenseText[];            /* "DEF/   ?" */
extern char gCardTextDefenceFormat[];            /* "DEF/%4d" */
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

/* Draws the data of the card: attribute, ATK and DEF or the icon of a Spell or Trap, and the
 * genre icons. Each picture is a block of two by two tiles. */
void CardText_DrawData(void) {
    char atkText[32];
    char defText[32];
    int genres[2];                      /* a bit for each genre */
    char *tiles;
    int i;
    int count;
    u16 *tile;

    {
        int attribute = Card_GetAttribute(gCardText.id);
        u16 *icon = Layer_GetMap(gCardText.foreground) + MAP_AT(0, 22);

        CardText_LoadAttributePicture(attribute);
        icon[0] = MAP_PALETTE(2) | 0x107;
        icon[1] = MAP_PALETTE(2) | 0x108;
        icon[MAP_COLUMNS] = MAP_PALETTE(2) | 0x109;
        icon[MAP_COLUMNS + 1] = MAP_PALETTE(2) | 0x10a;
    }
    tiles = (char *)Layer_GetTiles(gCardText.foreground) + ATTRIBUTE_TEXT_TILE * TILE_SIZE;
    MIi_CpuClearFast(0, tiles, 10 * 2 * TILE_SIZE);
    Text_InitArea(&gTextState, 10, 2);
    Text_DrawWithOutline(&gTextState, Card_GetAttributeName(Card_GetAttribute(gCardText.id)),
        tiles, 2, 2, 12);
    Text_WriteMap(&gTextState, Layer_GetMap(gCardText.foreground) + MAP_AT(2, 22),
        ATTRIBUTE_TEXT_TILE, 1);
    tiles = (char *)Layer_GetTiles(gCardText.foreground) + STATS_TEXT_TILE * TILE_SIZE;
    MIi_CpuClearFast(0, tiles, 17 * 2 * TILE_SIZE);
    if (Card_IsMonster(gCardText.id) != 0) {
        int halfWidth;
        int def;
        int atk;
        u16 *map;

        halfWidth = gTextSettings.halfWidth;
        atk = Card_GetAttackOrUnknown(gCardText.id);
        def = Card_GetDefenceOrUnknown(gCardText.id);
        if (atk == UNKNOWN_STAT) {
            __memcpy(atkText, gCardTextUnknownAtk, sizeof("ATK/   ?"));
        } else {
            sprintf(atkText, gCardAttackFormat, atk);
        }
        if (def == UNKNOWN_STAT) {
            __memcpy(defText, gCardUnknownDefenseText, sizeof("DEF/   ?"));
        } else {
            sprintf(defText, gCardTextDefenceFormat, def);
        }
        Text_InitArea(&gTextState, 17, 2);
        Text_SetSpacing(&gTextState, 8, 0);
        gTextSettings.halfWidth = 1;
        Text_DrawWithOutline(&gTextState, atkText, tiles, 1, 2, 12);
        Text_DrawWithOutline(&gTextState, defText, tiles, 71, 2, 12);
        gTextSettings.halfWidth = halfWidth;
        map = Layer_GetMap(gCardText.foreground) + MAP_AT(14, 22);
        Text_WriteMap(&gTextState, map, STATS_TEXT_TILE, 1);
    } else {
        int kind = Card_GetIcon(gCardText.id);
        u16 *icon = Layer_GetMap(gCardText.foreground) + MAP_AT(14, 22);
        char *text;
        u16 *map;

        CardText_LoadIconPicture(kind);
        icon[0] = MAP_PALETTE(3) | 0x10b;
        icon[1] = MAP_PALETTE(3) | 0x10c;
        icon[MAP_COLUMNS] = MAP_PALETTE(3) | 0x10d;
        icon[MAP_COLUMNS + 1] = MAP_PALETTE(3) | 0x10e;
        Text_InitArea(&gTextState, 15, 2);
        text = Card_GetIconName(kind);
        Text_DrawWithOutline(&gTextState, text, tiles, 2, 2, 12);
        map = Layer_GetMap(gCardText.foreground) + MAP_AT(16, 22);
        Text_WriteMap(&gTextState, map, STATS_TEXT_TILE, 1);
    }
    /* Display at most six genre icons, in the order given by the table. */
    tile = Layer_GetMap(gCardText.foreground) + MAP_AT(0, 20);
    Card_ReadGenres(gCardText.id, genres);
    {
        u16 entry;
        int firstTile;

        count = 0;
        firstTile = 0x10f;
        for (i = 0; i < GENRE_COUNT; i++) {
            int genre = gCardGenreDisplayOrder[i];

            if (((unsigned int)genres[genre / 32] >> (genre & 31)) & 1) {
                entry = firstTile | MAP_PALETTE(count + 6);
                CardText_LoadEffectPicture(count, genre);
                tile[0] = entry;
                tile[1] = entry + 1;
                tile[MAP_COLUMNS] = entry + 2;
                tile[MAP_COLUMNS + 1] = entry + 3;
                count++;
                tile += 2;
                firstTile += 4;
                if (count >= GENRE_ICONS) {
                    break;
                }
            }
        }
    }
    for (; count < GENRE_ICONS; count++) {
        tile[0] = tile[1] = 0;
        tile[MAP_COLUMNS] = tile[MAP_COLUMNS + 1] = 0;
        tile += 2;
    }
}
