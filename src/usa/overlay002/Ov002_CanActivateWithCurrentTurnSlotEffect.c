/* Ov002_CanActivateWithCurrentTurnSlotEffect: unpack the slot word at +2 (bit0 flag, bits1..5 kind) and
 * forward with the u16 at +0 to Ov002_SlotHasCurrentTurnEffect. Tail-call. */
#include "ov002_core.h"
struct S0220d070 { u16 b0 : 1; u16 f1 : 5; };
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
struct Ov002Effect;
int Ov002_CanActivateWithCurrentTurnSlotEffect(struct Ov002Effect *arg0) {
    struct S0220d070 *s = (struct S0220d070 *)((char *)arg0 + 2);
    return Ov002_SlotHasCurrentTurnEffect(s->b0, s->f1, *(u16 *)arg0);
}
