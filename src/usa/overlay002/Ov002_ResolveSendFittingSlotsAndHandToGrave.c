#include "../game/ov002_chain.h"

extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotsToGrave(Ov002Effect *effect, int mask);
extern int Ov002_GetFittingSlots(void *effect);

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
