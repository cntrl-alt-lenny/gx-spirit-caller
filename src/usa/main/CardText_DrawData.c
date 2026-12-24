#include <nitro/mi.h>
#include <runtime/stdio.h>

typedef unsigned short u16;
typedef struct { unsigned int a,b; char pad8[0x14]; unsigned int low8:8; unsigned int:24; char pad20[4]; unsigned int:17; unsigned int mid4:4; unsigned int:11; } state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct { int active, id; char pad8[0x60]; int bg, fg; } State;
extern State gCardText;
extern state_t gTextState;
extern int gTextSettings;
extern int data_020be9dc[];
extern char data_020c6c64[], data_020c6c70[], data_020c6c78[], data_020c6c84[];
extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern void Text_InitArea(state_t *p, int a, int b);
extern void Text_SetSpacing(void *p, int b, int c);
extern void Text_WriteMap(Dims02001e94 *p, u16 *dst, int val, int shift);
extern void Text_DrawWithOutline(void *a0, char *a1, int a2, int a3, int a4, int a5);
extern int Layer_GetMap(int sel);
extern int Layer_GetTiles(int sel);
extern void Card_ReadGenres(int unused, int *out);
extern char *Card_GetAttributeName(int idx);
extern char *Card_GetIconName(int idx);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttackOrUnknown(int unused0);
extern int Card_GetDefenceOrUnknown(int unused0);
extern void CardText_LoadIconPicture(int a);
extern void CardText_LoadAttributePicture(int a0);
extern void CardText_LoadEffectPicture(int a0, int a1);
extern int Card_IsMonster(int x);

void CardText_DrawData(void) {
    char atkText[0x20];
    char defText[0x20];
    int bits[2];
    int base;
    int i;
    int count;
    u16 *tile;

    {
        int kind = Card_GetAttribute(gCardText.id);
        u16 *icon = (u16 *)(Layer_GetMap(gCardText.fg) + 0x580);
        CardText_LoadAttributePicture(kind);
        icon[0] = 0x2107;
        icon[1] = 0x2108;
        icon[0x20] = 0x2109;
        icon[0x21] = 0x210a;
    }
    base = Layer_GetTiles(gCardText.fg) + 0x1e60;
    MIi_CpuClearFast(0, (void *)base, 0x280);
    Text_InitArea(&gTextState, 10, 2);
    Text_DrawWithOutline(&gTextState, Card_GetAttributeName(Card_GetAttribute(gCardText.id)), base, 2, 2, 12);
    Text_WriteMap((Dims02001e94 *)&gTextState, (u16 *)(Layer_GetMap(gCardText.fg) + 0x584), 0xf3, 1);
    base = Layer_GetTiles(gCardText.fg) + 0x1a20;
    MIi_CpuClearFast(0, (void *)base, 0x440);
    if (Card_IsMonster(gCardText.id) != 0) {
        int old;
        int def;
        int atk;
        u16 *map;
        old = gTextSettings;
        atk = Card_GetAttackOrUnknown(gCardText.id);
        def = Card_GetDefenceOrUnknown(gCardText.id);
        if (atk == 0xffff) __memcpy(atkText, data_020c6c64, 9);
        else sprintf(atkText, data_020c6c70, atk);
        if (def == 0xffff) __memcpy(defText, data_020c6c78, 9);
        else sprintf(defText, data_020c6c84, def);
        Text_InitArea(&gTextState, 0x11, 2);
        Text_SetSpacing(&gTextState, 8, 0);
        gTextSettings = 1;
        Text_DrawWithOutline(&gTextState, atkText, base, 1, 2, 12);
        Text_DrawWithOutline(&gTextState, defText, base, 0x47, 2, 12);
        gTextSettings = old;
        map = (u16 *)(Layer_GetMap(gCardText.fg) + 0x59c);
        Text_WriteMap((Dims02001e94 *)&gTextState, map, 0xd1, 1);
    } else {
        int kind = Card_GetIcon(gCardText.id);
        u16 *icon = (u16 *)(Layer_GetMap(gCardText.fg) + 0x59c);
        char *text;
        u16 *map;
        CardText_LoadIconPicture(kind);
        icon[0] = 0x310b;
        icon[1] = 0x310c;
        icon[0x20] = 0x310d;
        icon[0x21] = 0x310e;
        Text_InitArea(&gTextState, 0xf, 2);
        text = Card_GetIconName(kind);
        Text_DrawWithOutline(&gTextState, text, base, 2, 2, 12);
        map = (u16 *)(Layer_GetMap(gCardText.fg) + 0x5a0);
        Text_WriteMap((Dims02001e94 *)&gTextState, map, 0xd1, 1);
    }
    tile = (u16 *)(Layer_GetMap(gCardText.fg) + 0x500);
    Card_ReadGenres(gCardText.id, bits);
    {
        u16 val;
        int t;
        count = 0;
        t = 0x10f;
        for (i = 0; i < 34; i++) {
            int idx = data_020be9dc[i];
            if (((unsigned int)bits[idx / 32] >> (idx & 31)) & 1) {
                val = t | ((count + 6) << 12);
                CardText_LoadEffectPicture(count, idx);
                tile[0] = val;
                tile[1] = val + 1;
                tile[0x20] = val + 2;
                tile[0x21] = val + 3;
                count++;
                tile += 2;
                t += 4;
                if (count >= 6) break;
            }
        }
    }
    for (; count < 6; count++) {
        tile[0] = tile[1] = 0;
        tile[0x20] = tile[0x21] = 0;
        tile += 2;
    }
}
