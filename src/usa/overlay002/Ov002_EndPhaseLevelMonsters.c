#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"
#include "../game/ov002_slot_stats.h"

int Ov002_EndPhaseLevelMonsters(void) {
    while (DUEL.scanIndex < 2 * MONSTER_SLOTS) {
        u32 player;
        u32 slot = DUEL.scanIndex % MONSTER_SLOTS;
        player = DUEL.turnPlayer ^ (DUEL.scanIndex / MONSTER_SLOTS);
        int id = Ov002_GetSlotCardId(player, slot);
        switch (id) {
        case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
        case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
        case MYSTIC_SWORDSMAN_LV2:
        case MYSTIC_SWORDSMAN_LV4:
        case ARMED_DRAGON_LV5:
            if (SLOT(player, slot).faceUp != 0) {
                Ov002Slot *entry = &SLOT(player, slot);
                Ov002_TryTriggerEffect(
                        CARD_TRIGGER(TRIGGER_BITS(EVENT_END_PHASE), player, slot, id),
                        (u16)(COPY(entry->card)), 0);
                DUEL.scanIndex++;
                return 0;
            }
            break;
        }
        DUEL.scanIndex++;
    }
    return 1;
}
