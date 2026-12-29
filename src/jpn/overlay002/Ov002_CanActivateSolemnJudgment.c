#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"

extern int Card_IsNegationException12D3Or147E(int card);

int Ov002_CanActivateSolemnJudgment(Ov002Effect *self, Ov002Effect *p) {
    unsigned int k;
    if (p != 0) {
        if (Card_IsMonster(p->id) != 0) return 0;
        if (p->slot > 10) return 0;
        if (p->category != 0) return 0;
        return Card_IsNegationException12D3Or147E(p->id) == 0;
    }
    k = self->event;
    if (k != 0x1f && k != 0x20 && k != 0x21) goto end;
    if (gOv002_Duel.players[self->eventPlayer & 1].slots[self->eventSlot].card.id != 0) return 1;
end:
    return 0;
}
