#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_records.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);

int Ov002_ResolveUnionEquipOrSummon(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        unsigned kind = effect->slot;
        unsigned side = effect->player;
        unsigned number = effect->copy;
        Ov002Slot *row = DUEL.players[side & 1].slots;
        if (number != COPY(row[kind].card)) {
            return 0;
        }
        if (kind <= 4) {
            if (Ov002_IsTargetStillThere(effect, 0, 0)) {
                int pair = Ov002_GetTargetSlot(effect, 0);
                int low = (u8)pair;
                int high = (u8)((u16)pair >> 8);
                EFFECTS.targetIndex = Ov002_FindFreeSpellZone(effect->player);
                if (Ov002_MeetsEquipRules(effect, low, high) == 1 && EFFECTS.targetIndex >= 0) {
                    Ov002_MoveSlotByEffect(effect, effect->player, effect->slot, effect->player,
                            EFFECTS.targetIndex);
                    Ov002_QueueLinkSlots(effect->player, (u16)((u8)effect->player |
                            ((u8)EFFECTS.targetIndex << 8)), (u16)((u8)low | ((u8)high << 8)), 11);
                    return 0x7f;
                }
            }
        } else {
            EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(side);
            if (Ov002_CanSpecialSummon(effect->player)) {
                if (EFFECTS.targetIndex >= 0) {
                    Ov002_StartSpecialSummon(effect->player, &SLOT(effect->player,
                            effect->slot).card, 1,
                            0, 0);
                } else {
                    Ov002_DestroySlotBySourceId(effect->player, effect->slot, 0, 0);
                }
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f:
        Ov002_QueueAddSlotEffect(effect->player, EFFECTS.targetIndex, EFFECT_KEY_ONCE_PER_TURN, 2,
                0);
        if (effect->id != DUEL.records[effect->copy].id) {
            Ov002_DestroySlotBySourceId(effect->player, EFFECTS.targetIndex, 0, 0);
        }
        if (effect->player == DUEL_INFO.localPlayer) {
            if (EFFECTS.targetIndex >= 5) {
                Ov002_AddToDuelRecord(0x30, 1);
            }
            Ov002_AddToDuelRecord(0x31, 1);
        }
        return 0;
    }
    return 0;
}
