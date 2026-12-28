#include "../game/ov002_ai.h"

extern int Card_IsArchfiend(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, void *fn);
extern int func_ov002_02292fdc(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_AiUsesFallingDown(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFaceUpMonstersWhere(effect->player, (void *)Card_IsArchfiend) == 0) {
        return 0;
    }
    return func_ov002_02292fdc(effect, previous);
}
