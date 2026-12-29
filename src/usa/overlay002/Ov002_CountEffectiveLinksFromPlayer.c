#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_slot_effects.h"

extern unsigned int Card_GetType(int id);

int Ov002_CountEffectiveLinksFromPlayer(int player, int slot, int sourceId, int sourcePlayer) {
    if (Card_GetType(sourceId) == CARD_TYPE_TRAP) {
        if (Ov002_IsUnaffectedByTrap(player, slot, player != sourcePlayer) != 0) {
            return 0;
        }
    } else {
        if (Ov002_IsUnaffectedBySpell(player, slot, player != sourcePlayer) != 0) {
            return 0;
        }
    }
    return Ov002_CountEnabledLinksFromPlayer(player, slot, sourceId, sourcePlayer);
}
