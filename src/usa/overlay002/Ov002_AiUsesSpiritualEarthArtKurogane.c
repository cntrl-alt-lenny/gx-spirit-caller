#include "../game/ov002_ai.h"

extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern unsigned int Card_GetLevel(int id);

int Ov002_AiUsesSpiritualEarthArtKurogane(Ov002Effect *effect) {
    int i;

    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        int player = effect->player;
        if (Ov002_EffectFitsSlot(effect, player, i)) {
            unsigned int side = (effect->player) & 1;
            unsigned int flags = DUEL.players[side].slots[i].flags;
            if (((flags >> 22) & 1) + ((flags >> 23) & 1)) {
                if ((int)Card_GetLevel(DUEL.players[side].slots[i].card.id) <= 4) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
