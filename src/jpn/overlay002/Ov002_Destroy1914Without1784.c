#include "../game/ov002_effects.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountFaceUpSlotMatches(int player, int cardId);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

int Ov002_Destroy1914Without1784(void) {
    int player, slot, pass;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, 0x1914) != 0 &&
                    Ov002_CountFaceUpSlotMatches(0, 0x1784) == 0 &&
                    Ov002_CountFaceUpSlotMatches(1, 0x1784) == 0) {
                Ov002_DestroySlotByCardId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
