#include "ov004_wifi.h"

extern void NNSi_G2dTextCanvasDrawText(TextCanvas *a0, int x, int y, int a3, int flags, const void *a5);

void func_ov004_021fefd0(UiCanvas *obj, int x, int y, int a3, int flags, const u16 *a5)
{
    NNSi_G2dTextCanvasDrawText(&obj->text, x, y, a3, flags, a5);
}
