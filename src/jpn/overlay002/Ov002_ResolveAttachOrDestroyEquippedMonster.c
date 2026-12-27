#include "../game/ov002_effect_steps.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_IsUnaffectedBySpell(int, int, int);
extern int Ov002_CanOpposingCardDestroySlot(int, int, u16, int, int e);
extern int Ov002_GetSlotAttack(int, int);
extern int Ov002_DestroySlotByCardId(int, int, int, int);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ResolveEquipSelfOrChangeLifePoints(Ov002Effect *self, int);

int Ov002_ResolveAttachOrDestroyEquippedMonster(Ov002Effect *effect, int previous) {
    int player, idx;
    int pair;
    Ov002Slot *slot;

    if (effect->event == 2) {
        slot = DUEL.players[effect->player & 1].slots;
        if (effect->copy != COPY(slot[effect->slot].card)) {
            return 0;
        }
        func_ov002_021e2a4c();
        pair = Ov002_GetEquippedSlot(effect->player, effect->slot);
        player = (u8)pair;
        idx = (u8)((u16)pair >> 8);
        if (effect->id == BLAST_SPHERE) {
            Ov002_DestroySlotByCardId(effect->player, effect->slot, 0, 0);
        }
        if (Ov002_CanOpposingCardDestroySlot(player, idx, effect->id, effect->slot, 1)) {
            if (!Ov002_IsUnaffectedBySpell(player, idx, player != effect->player)) {
                Ov002_DestroySlotByCardId(player, idx, player != effect->player, effect->id);
            }
        }
        if (effect->id == BLAST_SPHERE) {
            Ov002_DealEffectDamage(effect, 1 - effect->player, Ov002_GetSlotAttack(player, idx));
        }
        func_ov002_021e2b6c();
        return 0;
    }
    return Ov002_ResolveEquipSelfOrChangeLifePoints(effect, previous);
}
