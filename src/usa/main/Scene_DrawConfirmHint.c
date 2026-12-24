/* Scene_DrawConfirmHint — flag-test branch into two call paths; returns 1. */

#include <nitro/g2.h>
#include <nitro/mi.h>

extern unsigned char gSharedState[];   /* field at +0x38 */
extern int  gTextState;
extern char data_020c43e4[];
extern void Text_Draw(void *a, char *b, void *c, int d, int e, int f);

int Scene_DrawConfirmHint(void)
{
    if (*(unsigned int *)(gSharedState + 0x38) & 0x10) {
        void *p = G2_GetBG1CharPtr();
        Text_Draw(&gTextState, data_020c43e4, p, 0xc0, 0xb0, 0xa);
    } else {
        Fill32(0, (char *)G2_GetBG1CharPtr() + 0x5b00, 0x100);
        Fill32(0, (char *)G2_GetBG1CharPtr() + 0x5f00, 0x100);
    }
    return 1;
}
