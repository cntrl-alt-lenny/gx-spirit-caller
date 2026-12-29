#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"
#include "../game/ov002_slot_stats.h"

int Ov002_EndPhaseCard5822(int turnPlayer) {
    int i;
    for (i = 0; i < 2; i++) {
        int index;
        int side = turnPlayer ^ i;
        Ov002Player *row = &DUEL.players[side & 1];
        for (index = row->removedCount - 1; index >= 0; index--) {
            Ov002CardWord *card = &row->removed[index];
            if (card->id == 0x16be && card->used == 0 && card->fromEarlierTurn == 0 &&
                    Ov002_IsCardVisible(side, REMOVED, index)) {
                unsigned packed = ((unsigned)(side << 31) & 0x80000000) |
                                  (0x400000 | (REMOVED << 16)) | (EVENT_END_PHASE << 25) |
                                  (u16)card->id;
                if (Ov002_TryTriggerEffect(packed, (u16)(COPY_AT(card)), 0)) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
