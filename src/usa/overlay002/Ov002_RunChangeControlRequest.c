#include "../game/ov002_turn.h"

extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueMoveSlot(unsigned short source, unsigned short destination);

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
            Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot, 1, 0);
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
