#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"


int Ov002_CanTurnMonsterFaceDown(int player) {
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(player, 0xB, 0x1A1B) == 0;
}
