#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf09c[];
extern int Ov002_CanSpecialSummon(int);

int func_ov002_0220d3e0(Ov002Effect *effect, int unusedContext) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (*(int *)(data_ov002_022cf09c + (effect->player & 1) * (int)sizeof(Ov002Player)) == 0) {
        int filter = Ov002_GetCardListArgument(effect);
        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
