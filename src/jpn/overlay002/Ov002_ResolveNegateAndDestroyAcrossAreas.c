#include "../game/ov002_chain.h"

extern unsigned int Ov002_FindCard(u32 copy);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_QueueDestroyCardInBattleBuffer(Ov002Effect *effect, int battleSide);
extern void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);
extern void Ov002_DestroyDeckCard(int player, int index, int opposing);
extern void Ov002_QueueDeckShuffle(int player);
extern int gOv002_Battle[];

/* Negates the previous link and requests the destruction of its card where that card is now: on
 * the field, in the hand or in the Deck. */
int Ov002_ResolveNegateAndDestroyAcrossAreas(Ov002Effect *effect, Ov002Effect *previous) {
    unsigned int packed;
    int kind;

    if (!previous) return 0;
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    packed = Ov002_FindCard(previous->copy);
    Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    kind = ((u16)packed >> 8) & 0xff;
    if ((unsigned int)kind <= FIELD_SLOT) {
        if ((u16)(packed >> 16)) {
            Ov002_QueueDestroyCardInBattleBuffer(effect,
                    gOv002_Battle[1] == previous->player && gOv002_Battle[8] == previous->slot);
        } else {
            Ov002_DestroySlot(effect, previous->player, previous->slot);
        }
    } else if (kind == HAND) {
        int side = previous->player;
        int index = (u16)(packed >> 16);
        Ov002Player *row = &gOv002_Duel.players[side & 1];
        Ov002_DestroyHandCard(side, (u16)index, &row->hand[(u16)index], side != effect->player);
    } else if (kind == DECK) {
        int side = packed & 0xff;
        Ov002_DestroyDeckCard(side, (u16)(packed >> 16), side != effect->player);
        Ov002_QueueDeckShuffle(side);
    }
    return 0;
}
