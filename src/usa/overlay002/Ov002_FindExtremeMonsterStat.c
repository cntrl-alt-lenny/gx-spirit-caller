#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FindExtremeMonsterStat(Ov002Effect *p, unsigned short *out) {
    int j, i;
    int best = -1;
    int value;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 5; i++) {
            if (Ov002_EffectStillFitsSlot(p, j, i)) {
                switch (p->id) {
                case WIDESPREAD_RUIN:
                case BOTTOMLESS_SHIFTING_SAND:
                case HAMMER_SHOT:
                    value = Ov002_GetSlotAttack(j, i);
                    if (best < 0 || value > best) {
                        best = value;
                        if (out) {
                            *out = (unsigned char)j | ((unsigned char)i << 8);
                        }
                    }
                    break;
                case FISSURE:
                case CHTHONIAN_BLAST:
                    value = Ov002_GetSlotAttack(j, i);
                    if (best < 0 || value < best) {
                        best = value;
                        if (out) {
                            *out = (unsigned char)j | ((unsigned char)i << 8);
                        }
                    }
                    break;
                case SMASHING_GROUND:
                    value = Ov002_GetSlotDefense(j, i);
                    if (best < 0 || value > best) {
                        best = value;
                        if (out) {
                            *out = (unsigned char)j | ((unsigned char)i << 8);
                        }
                    }
                    break;
                }
            }
        }
    }
    return best;
}

