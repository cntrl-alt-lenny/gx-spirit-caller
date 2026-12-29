#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_slot_stats.h"

void Ov002_RecordSlotAttack(int player, int slot) {
    u32 *flags = &FLAGS(PLAYER_OFFSET(player), slot);

    *flags |= SLOT_POSITION_CHANGE_BLOCKED;
    *flags |= 1 << (((*flags >> 22) & 1) ? 23 : 22);
    switch (Ov002_GetSlotCardId(player, slot)) {
    case 0x186c:
    case ELEMENTAL_HERO_AVIAN:
    case 0x19c1:
    case CHIMERATECH_OVERDRAGON:
        Ov002_AppendSlotEffect(player, slot, 1, Ov002_GetSlotCardId(player, slot), 0);
        break;
    }
}
