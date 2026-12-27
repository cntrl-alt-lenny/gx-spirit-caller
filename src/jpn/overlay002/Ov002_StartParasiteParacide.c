#include "game/ov002_areas.h"

/* Ov002_StartParasiteParacide: helper(bit0, 11, 0x12a1, field9); return 1. */

struct F021f6068_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F021f6068_F4 {
    unsigned short pad6   : 6;
    unsigned short field9 : 9;
    unsigned short top    : 1;
};
struct F021f6068_Self {
    unsigned short pad0;
    struct F021f6068_F2 f2;
    struct F021f6068_F4 f4;
};

extern void Ov002_QueueUpdateEffectNodeToClear(unsigned int bit, unsigned int k, unsigned int lit, unsigned int fld);

int Ov002_StartParasiteParacide(struct F021f6068_Self *self) {
    Ov002_QueueUpdateEffectNodeToClear(self->f2.bit0, PLAYER_EFFECTS, 0x12a1, self->f4.field9);
    return 1;
}
