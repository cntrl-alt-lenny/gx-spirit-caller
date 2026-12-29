#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_request.h"

extern int Card_IsNegationException12D3Or147E(int card);

int Ov002_ResolveVanitysCall(Ov002Effect *effect) {
    int i = EFFECTS.current - 1;
    Ov002Effect *link;

    if (i >= 0) {
        link = &LINKS[i];
        do {
            if (Card_IsNegationException12D3Or147E(link->id) == 0) {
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
