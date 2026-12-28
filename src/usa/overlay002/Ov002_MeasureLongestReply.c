#include "../game/ov002_dialog.h"
#include <nitro/g2.h>

typedef unsigned int u32;

typedef struct { int pad0[2]; int a; int b; } Data;

extern Data gTextState;
extern int Ov002_GetVisibleListCardId(int index);
extern void Ov002_StripDialogColourCodes(char *destination, int text);
extern int func_020aace8(char *plainText);
extern void Text_InitArea(Data *text, int width, int height);
extern char *DialogText_Get(int index);
extern void Text_Draw8bppWithPalette(Data *text, char *string, char *tiles, int c, int e, int size);

int Ov002_MeasureLongestReply(Ov002Dialog *self) {
    char plainText[0x100];

    int longest = 0;
    int maxLength = 0;
    int i;
    char *base;
    for (i = 0; i < self->count; i++) {
        int replyId = Ov002_GetVisibleListCardId(i);
        if (replyId) {
            int length;
            Ov002_StripDialogColourCodes(plainText, replyId);
            length = func_020aace8(plainText);
            if (maxLength < length) {
                maxLength = length;
                longest = replyId;
            }
        }
    }
    base = (char *)G2S_GetBG2CharPtr() + (((self->row << 5) + 1) << 6);
    Text_InitArea(&gTextState, 0x18, 0x12);
    Text_Draw8bppWithPalette(&gTextState, DialogText_Get(longest), base, 0, 4, 0xc);
    return (int)((u32)(((gTextState.a != 0) ? 1 : 0) * 0xc + gTextState.b + 7) >> 3) - 1;
}
