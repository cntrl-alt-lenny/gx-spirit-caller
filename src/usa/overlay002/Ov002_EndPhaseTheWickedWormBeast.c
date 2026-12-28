#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

enum { THE_WICKED_WORM_BEAST = 0xfbd };

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_ReturnSlotToHandByCardId(int p, int slot, int q, u16 val);

int Ov002_EndPhaseTheWickedWormBeast(int turnPlayer) {
    unsigned slot = DUEL.scanIndex;
    while (slot <= LAST_MONSTER_SLOT) {
        if (Ov002_IsCardActiveAt(turnPlayer, slot, THE_WICKED_WORM_BEAST) != 0) {
            Ov002Slot *entry = &SLOT(turnPlayer, slot);
            Ov002_QueueCardActivation(turnPlayer, slot, COPY(entry->card));
            Ov002_ReturnSlotToHandByCardId(turnPlayer, slot, 0, 0);
            DUEL.scanIndex++;
            return 0;
        }
        slot = DUEL.scanIndex + 1;
        DUEL.scanIndex = slot;
    }
    return 1;
}
