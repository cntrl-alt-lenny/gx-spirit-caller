#include "../game/ov002_tables.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

int Ov002_StandbyMucusYolk(int turnPlayer) {
    u32 slot;
    slot = DUEL.scanIndex;
    while (slot <= LAST_MONSTER_SLOT) {
        if (Ov002_IsCardActiveAt(turnPlayer, slot, MUCUS_YOLK) != 0 &&
                Ov002_SlotHasEffectKind(turnPlayer, slot, MUCUS_YOLK, 2) != 0) {
            Ov002Slot *entry = &SLOT(turnPlayer, slot);
            Ov002_QueueCardActivation(turnPlayer, slot, COPY(entry->card));
            Ov002_QueueAddSlotEffect(
                    turnPlayer, slot, (u16)Ov002_GetSlotCardId(turnPlayer, slot), 3, 1);
            ++DUEL.scanIndex;
            return 0;
        }
        slot = ++DUEL.scanIndex;
    }
    return 1;
}
