typedef unsigned short u16;
typedef unsigned int u32;
#include "game/oam_manager.h"

u16 NNS_G2dGetOamManagerOamCapacity(OamManager *s) {
    int valid = 0;
    int last = s->sprites.to;

    if (s->sprites.current <= last + 1) {
        if (s->sprites.from <= (u32)last) {
            valid = 1;
        }
    }
    if (!valid) {
        return 0;
    } else {
        return (u16)(last - s->sprites.current + 1);
    }
}
