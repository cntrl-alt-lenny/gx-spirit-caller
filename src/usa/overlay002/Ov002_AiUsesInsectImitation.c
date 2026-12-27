#include "../game/ov002_ai.h"

extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_AiUsesInsectImitation(Ov002Effect *effect) {
    int i;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (Ov002_EffectFitsSlot(effect, effect->player, i) != 0) {
            int call2 = Ov002_GetSlotLevel(effect->player, i);
            if (Ov002_CountListableCards(effect->player, effect->id, call2) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
