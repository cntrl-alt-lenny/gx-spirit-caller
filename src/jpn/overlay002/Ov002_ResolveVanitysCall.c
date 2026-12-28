#include "../game/ov002_chain.h"

extern int IsValue12D3Or147E(int card);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DestroyNegatedSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestVanitysCallNegation(int player, int linkCount);

int Ov002_ResolveVanitysCall(Ov002Effect *effect) {
    int i = EFFECTS.current - 1;
    Ov002Effect *link;

    if (i >= 0) {
        link = &LINKS[i];
        do {
            if (IsValue12D3Or147E(link->id) == 0) {
                link->activationNegated = 1;
                link->effectNegated = link->activationNegated;
                link->sendToGrave = link->effectNegated;
                Ov002_DisableSlotCopyAndShowNegation(link->player, link->slot, link->copy);
                if (link->slot <= FIELD_SLOT) {
                    Ov002_DestroyNegatedSlot(effect, link->player, link->slot);
                }
            }
            link--;
        } while (--i >= 0);
    }
    Ov002_RequestVanitysCallNegation(1 - effect->player, EFFECTS.current);
    return 0;
}
