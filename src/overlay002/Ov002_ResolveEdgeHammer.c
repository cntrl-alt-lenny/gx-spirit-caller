/* Ov002_ResolveEdgeHammer: same df38/de94/764c/e2b3c/de4d8/e2c5c gate chain as
 * Ov002_ResolveStampingDestruction, but on success looks up a slot's id (table indexed
 * by byte0&1, byte1) and classifies it via Card_GetAttack before posting
 * Ov002_DealEffectDamage(self, 1-self->b0, classified). */
#include "ov002_core.h"

extern int Ov002_IsTargetStillThere(struct Ov002Self *self, int idx, int out);
extern int Ov002_EffectStillFitsSlot(struct Ov002Self *effect, int player, int slot);
extern int Ov002_TryDestroySlot(struct Ov002Self *self, int player, int idx);
extern int Ov002_DealEffectDamage(struct Ov002Self *card, int side, int amount);
extern int Card_GetAttack(int id);

int Ov002_ResolveEdgeHammer(struct Ov002Self *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot((struct node *)self, 0);
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
            func_ov002_021e2b3c();
            if (Ov002_TryDestroySlot(self, byte0, byte1) != 0) {
                struct Ov002Slot *slot = (struct Ov002Slot *)((char *)data_ov002_022cf16c
                    + (byte0 & 1) * 0x868 + byte1 * 0x14 + 0x30);
                int classified = Card_GetAttack(slot->id);
                Ov002_DealEffectDamage(self, 1 - self->b0, classified);
            }
            func_ov002_021e2c5c();
        }
    }
    return 0;
}
