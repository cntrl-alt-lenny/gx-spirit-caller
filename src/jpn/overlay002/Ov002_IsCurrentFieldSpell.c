#include "game/ov002_extra_cards.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_stats.h"

/* A Legendary Ocean also counts as Umi. */
int Ov002_IsCurrentFieldSpell(int cardId) {
    if (cardId == UMI && gOv002_Duel.fieldSpell == A_LEGENDARY_OCEAN) {
        return 1;
    }
    return gOv002_Duel.fieldSpell == cardId;
}
