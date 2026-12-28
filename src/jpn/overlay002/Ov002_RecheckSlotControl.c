#include "../game/ov002_turn.h"

extern int Ov002_IsControlChangeBlocked(int player, int slot);
extern int Ov002_GetSlotController(int player, int slot, int keptOnly);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_FindFreeSpellZone(int player);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueMoveSlot(u16 source, u16 destination);

/* Moves the card to the player who should control it. It is destroyed if there is no room (a trap
 * monster also needs a free back row zone). All slots share one count of the moves, which
 * Ov002_RecheckFieldEffects clears once nothing changes any more: the tenth destroys the card
 * instead, which ends an endless exchange. Returns 1 if a move or a destruction was asked for. */
int Ov002_RecheckSlotControl(int player, int slot) {
    int controller;
    int freeSlot;

    if (Ov002_IsControlChangeBlocked(player, slot) != 0) {
        return 0;
    }
    if (SLOT(player, slot).card.id != 0) {
        controller = Ov002_GetSlotController(player, slot, 0);
        if (controller != player) {
            freeSlot = Ov002_FindFreeMonsterZone(controller);
            if (Ov002_IsTrapMonster(player, slot) != 0) {
                if (Ov002_FindFreeSpellZone(1 - player) < 0) {
                    freeSlot = -1;
                }
            }
            if (freeSlot == -1) {
                Ov002_DestroySlotByCardId(player, slot, 1, 0);
            } else {
                if ((u32)++TURN.recheckCount >= 10) {
                    TURN.recheckCount = 0;
                    Ov002_DestroySlotByCardId(player, slot, 0, 0);
                } else {
                    Ov002_QueueMoveSlot((u16)((u8)player | ((u8)slot << 8)),
                            (u16)((u8)controller | ((u8)freeSlot << 8)));
                }
            }
            return 1;
        }
    }
    return 0;
}
