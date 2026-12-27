#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int func_ov002_0228c350(int player);
extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern int func_ov002_021c1d64(Ov002Effect *, int, int);
extern int Ov002_CanChangeControl(int self, int idx, int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetSlotAttack(int, int);

int func_ov002_02292fdc(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int i;
    int excluded2, excluded1, minimum;

    if (func_ov002_0228c350(effect->player) != 0) {
        return 1;
    }
    excluded2 = SPIRIT_REAPER;
    excluded1 = GEARFRIED_THE_IRON_KNIGHT;
    minimum = 1800;
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (Ov002_EffectFitsSlot((int)effect, 1 - effect->player, i) != 0 &&
                func_ov002_021c1d64(effect, 1 - effect->player, i) == 0 &&
                Ov002_CanChangeControl(1 - effect->player, i, effect->id) != 0) {
            int id = Ov002_GetSlotCardId(1 - effect->player, i);
            switch (id) {
            case GEARFRIED_THE_IRON_KNIGHT:
            case SPIRIT_REAPER:
                continue;
            }
            if (Ov002_GetSlotAttack(1 - effect->player, i) >= minimum) {
                return 1;
            }
        }
    }
    return 0;
}
