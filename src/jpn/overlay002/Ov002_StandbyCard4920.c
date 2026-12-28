#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountMonsters(int player);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int minFlipKind, int sourceId,
        int other);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov002_StandbyCard4920(int turnPlayer) {
    u32 slot;
    for (slot = DUEL.scanIndex; slot <= LAST_MONSTER_SLOT; slot = ++DUEL.scanIndex) {
        if (Ov002_IsCardActiveAt(turnPlayer, slot, 0x1338) &&
                Ov002_CountMonsters(turnPlayer) == 1) {
            Ov002Slot *entry = &SLOT(turnPlayer, slot);
            Ov002_QueueCardActivation(turnPlayer, slot, COPY(entry->card));
            if (SLOT(turnPlayer, slot).battlePosition == 0) {
                Ov002_QueueChangePosition(turnPlayer, slot, 0, 0, 0x1338, 0);
            }
            Ov002_QueueSetSlotFlag(turnPlayer, slot, 0x15, 1);
            DUEL.scanIndex++;
            return 0;
        }
    }
    return 1;
}
