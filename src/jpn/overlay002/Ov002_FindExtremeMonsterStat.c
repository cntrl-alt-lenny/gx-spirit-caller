#include "../game/ov002_effect.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotDefense(int player, int slot);

int Ov002_FindExtremeMonsterStat(Ov002Effect *p, unsigned short *out) {
    int j, i;
    int best = -1;
    int value;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 5; i++) {
            if (Ov002_EffectStillFitsSlot(p, j, i)) {
                switch (p->id) {
                case 0x1254:
                case 0x1540:
                case 0x17f2:
                    value = Ov002_GetSlotAttack(j, i);
                    if (best < 0 || value > best) {
                        best = value;
                        if (out) *out = (unsigned char)j | ((unsigned char)i << 8);
                    }
                    break;
                case 0x12e3:
                case 0x195e:
                    value = Ov002_GetSlotAttack(j, i);
                    if (best < 0 || value < best) {
                        best = value;
                        if (out) *out = (unsigned char)j | ((unsigned char)i << 8);
                    }
                    break;
                case 0x1711:
                    value = Ov002_GetSlotDefense(j, i);
                    if (best < 0 || value > best) {
                        best = value;
                        if (out) *out = (unsigned char)j | ((unsigned char)i << 8);
                    }
                    break;
                }
            }
        }
    }
    return best;
}

