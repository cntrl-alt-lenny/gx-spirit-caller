#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_GetSlotController(int player, int slot, int keptOnly);
extern void Ov002_QueueMoveCopyRemovedToGrave(u32 player, u32 copy);
extern void Ov002_QueueMoveCopyToSlotWithEffects(int sourcePlayer, int area, int copy,
        int targetPlayer, int slot, int faceUp, int battlePosition);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern int Ov002_RemoveSlotAndKeepEffects(Ov002Effect *effect, int player, int slot, int flags);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

/* When played, removes the target and saves its copy, controller and position in a player effect,
 * with a face-up bit that is always 1. Later that comes back in effect->value, and the
 * card returns to a free zone, or
 * goes to the graveyard if there is none. targetIndex holds the zone. */
int Ov002_ResolveTemporarilyRemoveMonster(Ov002Effect *effect) {
    if (effect->category == 0) {
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            int target = Ov002_GetTargetSlot(effect, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);

            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                Ov002Slot *slots = DUEL.players[player & 1].slots;
                int removed = COPY(slots[slot].card);

                if (!Ov002_RemoveSlotAndKeepEffects(effect, player, slot, 0x2000)) {
                    return 0;
                }
                if (!Card_IsToken(slots[slot].card.id)) {
                    u16 position = SLOT(player, slot).battlePosition;

                    Ov002_AddPlayerEffect(effect->player, effect->id, 1,
                            (u16)(Ov002_GetSlotController(player, slot, 1) * 4 + removed * 8 +
                            position * 2 + 1));
                }
            }
        }
        return 0;
    } else {
        int player = (effect->id == 0x1a02) ^ effect->player;
        unsigned copy = effect->value >> 3;
        unsigned controller = ((effect->value >> 2) & 1);
        unsigned position = ((effect->value >> 1) & 1);
        unsigned faceUp = (effect->value & 1);
        unsigned location = Ov002_FindCard(copy);
        int id = DUEL.records[copy].id;

        switch (EFFECTS.resolveResult) {
        case RESOLVE_BEGIN: {
            int removedPlayer = (u8)location;
            int freeSlot = Ov002_FindFreeMonsterZone(player);
            int area = (u8)((u16)location >> 8);

            EFFECTS.targetIndex = freeSlot;
            if (area != REMOVED) {
                return 0;
            }
            if (freeSlot < 0) {
                Ov002_QueueMoveCopyRemovedToGrave(removedPlayer, copy);
                return 0;
            }
            Ov002_QueueMoveCopyToSlotWithEffects(removedPlayer, REMOVED, copy, player, freeSlot,
                    faceUp, position);
            return 0x7f;
        }
        case 0x7f:
            if (!Card_IsMonster(id)) {
                Ov002_DestroySlotByCardId(player, EFFECTS.targetIndex, 0, effect->id);
            } else if (player != controller) {
                Ov002_QueueSetSlotFlag(player, EFFECTS.targetIndex, 0,
                        !(SLOT(player, EFFECTS.targetIndex).flags & 1));
            }
            return 0;
        }
    }
    return 0;
}
