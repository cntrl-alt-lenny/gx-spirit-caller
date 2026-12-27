#include "../game/ov002_ai.h"

extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);

int Ov002_AiHasFittingBorrowedMonster(Ov002Effect *effect) {
    int i;

    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        Ov002CardWord *slot = (Ov002CardWord *)((char *)&DUEL + (effect->player & 1) *
                (int)sizeof(Ov002Player) + 0x30 + i * (int)sizeof(Ov002Slot));
        if (slot->id != 0 && effect->player != slot->player) {
            if (Ov002_EffectFitsSlot(effect, effect->player, i) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
