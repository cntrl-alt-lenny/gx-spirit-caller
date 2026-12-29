#include "../game/ov002_turn_view.h"
#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveEternalDread(Ov002Effect *effect) {
    int player;
    int i;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022d008c.turnPlayer ^ i;
        if (Ov002_EffectStillFitsSlot(effect, player, FIELD_SLOT)) {
            Ov002_QueueChangeUncappedCounters(player, 10, 2);
        }
    }
    return 0;
}

