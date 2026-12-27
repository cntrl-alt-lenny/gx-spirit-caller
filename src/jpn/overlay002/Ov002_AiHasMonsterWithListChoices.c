#include "../game/ov002_ai.h"

extern int Ov002_EffectFitsSlot(void *effect, int player, int slot);
extern int Ov002_CountListableCards(int player, unsigned short card, int filter);

int Ov002_AiHasMonsterWithListChoices(Ov002Effect *effect) {
    int slot;

    slot = 0;
    for (; slot < 5; slot++) {
        if (Ov002_EffectFitsSlot(effect, effect->player, slot) != 0) {
            if (Ov002_CountListableCards(effect->player, effect->id, DUEL.players[effect->player &
                    1].slots[slot].card.id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
