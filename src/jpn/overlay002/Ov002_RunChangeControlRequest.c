#include "../game/ov002_turn.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_stats.h"

int Ov002_RunChangeControlRequest(int recipient, int sourceSlot) {
    int destination;
    int sourcePlayer;
    if (DUEL.requestState == 0) {
        destination = Ov002_FindFreeMonsterZone(recipient);
        sourcePlayer = 1 - recipient;
        if (Ov002_IsTrapMonster(sourcePlayer, sourceSlot) != 0) {
            if (Ov002_FindFreeSpellZone(recipient) < 0) {
                destination = -1;
            }
        }
        if (destination == -1) {
            Ov002_DestroySlotBySourceId(sourcePlayer, sourceSlot, 1, 0);
        } else {
            Ov002_QueueMoveSlot((u8)sourcePlayer | ((u8)sourceSlot << 8),
                    (u8)recipient | ((u8)destination << 8));
        }
        DUEL.replyValues[0] = destination;
        DUEL.requestState++;
        return 0;
    }
    return 1;
}
