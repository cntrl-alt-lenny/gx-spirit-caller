#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern unsigned Ov002_FindCard(unsigned copy);
extern int Ov002_FindFreeMonsterZone(int);
extern int Ov002_GetSlotController(int self, int idx, int mode);
extern void Ov002_QueueMoveCopyRemovedToGrave(unsigned, unsigned);
extern void Ov002_QueueMoveCopyToSlotWithEffects(int, int, int, int, int, int, int);
extern int Ov002_DestroySlotByCardId(int, int, int, int);
extern int Ov002_RemoveSlotAndKeepEffects(Ov002Effect *, int side, int index, int flags);
extern void Ov002_AddPlayerEffect(int player, int, int, int);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);

int Ov002_ResolveTemporarilyRemoveMonster(Ov002Effect *effect) {
    if (effect->category == 0) {
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            int pair = Ov002_GetTargetSlot(effect, 0);
            int side = (u8)pair;
            int slot = (u8)((u16)pair >> 8);
            if (Ov002_EffectStillFitsSlot((int)effect, side, slot)) {
                Ov002Slot *row = DUEL.players[side & 1].slots;
                int number = COPY(row[slot].card);
                if (!Ov002_RemoveSlotAndKeepEffects(effect, side, slot, 0x2000)) {
                    return 0;
                }
                if (!Card_IsToken(row[slot].card.id)) {
                    u16 value = SLOT(side, slot).value;
                    Ov002_AddPlayerEffect(effect->player, effect->id, 1,
                            (u16)(Ov002_GetSlotController(side, slot, 1) * 4 + number * 8 + value *
                            2 + 1));
                }
            }
        }
        return 0;
    } else {
        int side = (effect->id == 0x1a02) ^ effect->player;
        unsigned copy = effect->value >> 3;
        unsigned c = ((effect->value >> 2) & 1);
        unsigned b = ((effect->value >> 1) & 1);
        unsigned a = (effect->value & 1);
        unsigned pair = Ov002_FindCard(copy);
        int id = DUEL.records[copy].id;
        switch (EFFECTS.resolveResult) {
        case RESOLVE_BEGIN: {
            int owner = (u8)pair;
            int freeSlot = Ov002_FindFreeMonsterZone(side);
            int area = (u8)((u16)pair >> 8);
            EFFECTS.targetIndex = freeSlot;
            if (area != REMOVED) {
                return 0;
            }
            if (freeSlot < 0) {
                Ov002_QueueMoveCopyRemovedToGrave(owner, copy);
                return 0;
            }
            Ov002_QueueMoveCopyToSlotWithEffects(owner, REMOVED, copy, side, freeSlot, a, b);
            return 0x7f;
        }
        case 0x7f:
            if (!Card_IsMonster(id)) {
                Ov002_DestroySlotByCardId(side, EFFECTS.targetIndex, 0, effect->id);
            } else if (side != c) {
                Ov002_QueueSetSlotFlag(side, EFFECTS.targetIndex, 0, !(SLOT(side,
                        EFFECTS.targetIndex).flags & 1));
            }
            return 0;
        }
    }
    return 0;
}
