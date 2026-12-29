#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_slot_stats.h"

int Ov002_CanActivateAgainstLowLevelDefender(void) {
    int self;
    int idx;
    if (gOv002_Battle.direct != 0) {
        return 0;
    }
    self = gOv002_Battle.other;
    idx = gOv002_Battle.otherSlot;
    if (gOv002_Duel.players[self & 1].slots[idx].faceUp == 0) {
        return 0;
    }
    return Ov002_GetSlotLevel(self, idx) <= 3;
}
