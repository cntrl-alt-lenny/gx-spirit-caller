#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhasePowerBond(int player) {
    int damage;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, POWER_BOND) == 0) {
        return 1;
    }
    damage = Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, POWER_BOND);
    Ov002_QueueShowCardEffect(player, POWER_BOND);
    Ov002_QueueLoseLifePointsByEffect(player, damage, 0, POWER_BOND);
    Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, POWER_BOND, 0);
    return 0;
}
