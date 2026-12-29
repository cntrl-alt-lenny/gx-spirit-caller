#include "../game/download_play.h"

unsigned char Mb_GetGameInfoFlags(void) {
    WmParentParameter *p = &gMbCommWork->parameter;
    int a = p->unk12 ? 2 : 0;
    int b = p->openToChildren ? 1 : 0;
    int c = p->sharesKeys ? 4 : 0;
    int d = p->unk16 ? 8 : 0;

    return d | (c | (b | a));
}
