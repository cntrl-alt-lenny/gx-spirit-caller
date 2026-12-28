#include "../game/download_play.h"

unsigned char *Mb_WriteParentCommand(MbCommand *src, unsigned char *dst) {
    unsigned char *out = dst;
    unsigned char mode = src->type;
    out++;
    *dst = mode;
    switch (src->type) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        break;
    case 4:
        *out++ = src->game;
        *out++ = (src->game & 0xff00) >> 8;
        *out++ = src->block;
        *out++ = (src->block & 0xff00) >> 8;
        break;
    default:
        return 0;
    }
    return out;
}


