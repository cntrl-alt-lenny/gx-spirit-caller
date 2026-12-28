#include "../game/ov002_dialog.h"
#include <nitro/g2.h>

typedef unsigned int u32;

#include "../game/scene2d.h"
extern int Ov002_GetVisibleListCardId(int index);
extern void Ov002_StripDialogColourCodes(char *destination, int text);
extern int Runtime_GetStringLength(char *plainText);
extern void Text_InitArea(TextState *text, int width, int height);
extern char *DialogText_Get(int index);
extern void Text_Draw8bppWithPalette(TextState *text, const char *string, char *tiles, int c, int e, int size);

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
            length = Runtime_GetStringLength(plainText);
            if (maxLength < length) {
                maxLength = length;
                longest = replyId;
            }
        }
    }
    base = (char *)G2S_GetBG2CharPtr() + (((self->row << 5) + 1) << 6);
    Text_InitArea(&gTextState, 0x18, 0x12);
    Text_Draw8bppWithPalette(&gTextState, DialogText_Get(longest), base, 0, 4, 0xc);
    return (int)((u32)(((gTextState.x != 0) ? 1 : 0) * 0xc + gTextState.y + 7) >> 3) - 1;
}
