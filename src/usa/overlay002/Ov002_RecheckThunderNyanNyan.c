#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern int Ov002_HasFaceUpNonLightMonster(int player);

int Ov002_RecheckThunderNyanNyan(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, THUNDER_NYAN_NYAN) &&
                    Ov002_HasFaceUpNonLightMonster(player)) {
                Ov002_DestroySlotByCardId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
