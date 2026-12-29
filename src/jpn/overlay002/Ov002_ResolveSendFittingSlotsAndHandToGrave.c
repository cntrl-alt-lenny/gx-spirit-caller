#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveSendFittingSlotsAndHandToGrave(Ov002Effect *effect) {
    int side;

    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_SendSlotsToGrave(effect, Ov002_GetFittingSlots(effect));
        return 0x7f;
    case 0x7f:
        side = effect->player;
        if (DUEL.players[side & 1].handCount) {
            Ov002_SendHandCardToGrave(side, DUEL.players[side & 1].hand, 0);
            return 0x7f;
        }
        side = 1 - side;
        if (DUEL.players[side & 1].handCount) {
            Ov002_SendHandCardToGrave(side, DUEL.players[side & 1].hand, 1);
            return 0x7f;
        }
        return 0;
    }
    return 0;
}
