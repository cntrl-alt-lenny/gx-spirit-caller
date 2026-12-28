#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern s32 Ov002_IsCardActiveAt(s32 player, s32 slot, s32 cardId);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_DestroySlotByCardId(s32 player, s32 slot, s32 opposing, s32 cardId);

s32 Ov002_RecheckMysticalBeastSerket(void) {
    s32 player;
    s32 slot;
    s32 pass;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, MYSTICAL_BEAST_SERKET) != 0 &&
                    Ov002_CountFaceUpCardsOf(player, CATHEDRAL_OF_NOBLES) == 0) {
                Ov002_DestroySlotByCardId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
