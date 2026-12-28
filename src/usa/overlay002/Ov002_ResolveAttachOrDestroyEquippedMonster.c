#include "../game/ov002_effect_steps.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern int Ov002_CanOpposingCardDestroySlot(int player, int slot, int cardId, int sourceSlot,
        int check);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ResolveEquipSelfOrChangeLifePoints(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveAttachOrDestroyEquippedMonster(Ov002Effect *effect, Ov002Effect *previous) {
    int player, idx;
    int pair;
    Ov002Slot *slot;

    if (effect->event == 2) {
        slot = DUEL.players[effect->player & 1].slots;
        if (effect->copy != COPY(slot[effect->slot].card)) {
            return 0;
        }
        Ov002_BeginEventGroup();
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
        Ov002_EndEventGroup();
        return 0;
    }
    return Ov002_ResolveEquipSelfOrChangeLifePoints(effect, previous);
}
