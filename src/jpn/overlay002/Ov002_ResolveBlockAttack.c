#include "../game/ov002_effect.h"

extern char gOv002_Duel_BattlePosition[];

extern int Ov002_IsTargetStillThere(Ov002Effect *self, int idx, int *out);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int idx, int arg3, int arg4);

int Ov002_ResolveBlockAttack(Ov002Effect *effect) {
    int val;

    if (effect->effectNegated) {
        return 0;
    }

    if (Ov002_IsTargetStillThere(effect, 0, &val)) {
        int byte0 = val & 0xff;
        int bit0 = byte0 & 1;
        int byte1 = ((int)(unsigned short)val >> 8) & 0xff;
        int row = bit0 * 0x868;
        unsigned short cell = *(unsigned short *)(gOv002_Duel_BattlePosition + row + byte1 * 20);
        if (cell == 0) {
            Ov002_TryChangePosition(effect, byte0, byte1, 0, 0);
        }
    }
    return 0;
}
