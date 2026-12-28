struct Ov002Dialog;
#include "../game/ov002_list_view.h"

#include <nitro/mi.h>

typedef unsigned char u8;

typedef struct { u8 pixels[64]; } Tile;

typedef struct TextState TextState;
extern TextState gTextState;

extern void Text_InitArea(TextState *text, int width, int height);
extern int Text_IsFinished(TextState *text);
extern void Text_Draw8bppWithPalette(TextState *text, const char *string, char *tiles, int x, int y,
        int size);
extern char *Card_GetName(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GetCardListCount(void);
extern int Ov002_GetDisplayedListCardId(struct Ov002Dialog *dialog, int index);
extern void Ov002_CopyListGlyphTiles(u8 *dst, int x, int width, u8 *src);

static inline Tile *charBlock(int block) {
    return (Tile *)0x6600000 + block * 256;
}

void Ov002_DrawListCardDetails(Ov002Dialog *dialog) {
    Ov002ListView *list = &dialog->list;
    int count, i, cardId;
    Tile *dst, *icons, *digits;
    char text[8];

    if (Ov002_GetCardListCount() > DIALOG_VISIBLE_CARDS) {
        count = DIALOG_VISIBLE_CARDS;
    } else {
        count = Ov002_GetCardListCount();
    }
    Text_InitArea(&gTextState, 4, 2);
    i = 0;
    if (count <= 0) {
        return;
    }
    dst = charBlock(3) + 122;
    icons = charBlock(4) + 58;
    digits = charBlock(4) + 62;
    do {
        cardId = Ov002_GetDisplayedListCardId(dialog, list->scroll + i);
        switch (list->sort) {
        case SORT_LIST_ORDER:
        case SORT_NAME:
        case SORT_FRAME: {
            int length;
            void *row;
            const int *name = (const int *)Card_GetName(cardId);
            MIi_CpuClearFast(0, dst, 8 * sizeof(Tile));
            *(int *)text = *name;
            row = dst;
            for (length = 4; length >= 1; length--) {
                text[length] = 0;
                Text_Draw8bppWithPalette(&gTextState, text, row, 4, 2, 12);
                if (Text_IsFinished(&gTextState)) {
                    break;
                }
            }
            break;
        }
        case SORT_ATTACK:
        case SORT_DEFENCE:
        case SORT_LEVEL:
            if (Card_IsMonster(cardId)) {
                u8 * icon = icons[list->sort - 2].pixels;
                u8 * digit;
                int x, value;
                MIi_CpuClearFast(0, dst, 8 * sizeof(Tile));
                x = 26;
                value = 0;
                switch (list->sort) {
                case SORT_ATTACK:
                    Ov002_CopyListGlyphTiles(dst->pixels, 0, 8, icon);
                    value = Card_GetAttack(cardId);
                    break;
                case SORT_DEFENCE:
                    Ov002_CopyListGlyphTiles(dst->pixels, 0, 8, icon);
                    value = Card_GetDefence(cardId);
                    break;
                case SORT_LEVEL:
                    Ov002_CopyListGlyphTiles(dst->pixels, 6, 8, icon);
                    x = 20;
                    value = Card_GetLevel(cardId);
                    break;
                }
                digit = (u8 *)digits;
                do {
                    Ov002_CopyListGlyphTiles(dst->pixels, x, 6, digit + value % 10 * sizeof(Tile));
                    x -= 6;
                    value /= 10;
                } while (value != 0);
            }
            break;
        case SORT_ATTRIBUTE:
        case SORT_TYPE:
            break;
        }
        dst += 8;
        i++;
    } while (i < count);
}
