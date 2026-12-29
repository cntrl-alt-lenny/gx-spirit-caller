#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseTwinHeadedBehemoth(int turnPlayer) {
    if ((u32)TURN.scanIndex >= 2) {
        goto done;
    }
    do {
        int player = turnPlayer ^ TURN.scanIndex;
        int copy = Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, TWIN_HEADED_BEHEMOTH);

        if (copy > 0) {
            int location = Ov002_FindCard(copy);
            u32 area = ((u16)location >> 8) & 0xff;

            if (area == GRAVE) {
                u32 packed =
                        (((u32)player << 31) & 0x80000000) |
                        ((EVENT_END_PHASE << 25) | 0x400000 | (GRAVE << 16) | TWIN_HEADED_BEHEMOTH);
                Ov002_TryTriggerEffect(packed, (u16)copy, 0);
            }
            Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, TWIN_HEADED_BEHEMOTH, 0);
            return 0;
        }
        TURN.scanIndex = TURN.scanIndex + 1;
    } while ((u32)TURN.scanIndex < 2);

done:
    return 1;
}
