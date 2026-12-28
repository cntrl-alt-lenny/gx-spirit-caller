/* Ov002_FitsSlotTributeGravekeeperExcept158C (ov002): guard chain via Ov002_GetSlotCardId's "kind"
 * result (passed straight through to Card_IsGravekeeper, still in r0), the
 * effect's player bit, Ov002_CanTribute, then a final
 * gOv002_Duel_SlotActive table check. C-60 table family for the tail.
 */
#include "game/ov002_effect.h"

extern u8  gOv002_Duel_SlotActive[];
extern int Card_IsGravekeeper(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_FitsSlotTributeGravekeeperExcept158C(Ov002Effect *effect, int side, int state)
{
    int kind;
    int owner;

    kind = Ov002_GetSlotCardId(side, state);
    if (state > 4) {
        return 0;
    }
    if (Card_IsGravekeeper(kind) == 0) {
        return 0;
    }
    if (kind == 0x158c) {
        return 0;
    }

    owner = effect->player;
    if (Ov002_CanTribute(owner, side, state) == 0) {
        goto ret0;
    }

    owner = effect->player;
    if (owner == side) {
        goto ret1;
    }
    if (*(u16 *)(gOv002_Duel_SlotActive + (side & 1) * 0x868 + state * 0x14) == 0) {
        goto ret0;
    }

ret1:
    return 1;

ret0:
    return 0;
}
