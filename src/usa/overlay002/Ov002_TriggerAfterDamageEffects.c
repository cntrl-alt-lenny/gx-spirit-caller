#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Card_GetFlipKind(int id);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *card);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter, unsigned short value);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 copy, int value);
extern int Ov002_ApplyDuplicateRule1343(void);
extern int Ov002_RecheckReaperDestruction(void);

/* Using the macro directly changes the compiled instructions. */
static inline u32 pack(u32 player, u32 slot, int cardId) {
    return CARD_TRIGGER(AFTER_DAMAGE_TRIGGER, player, slot, cardId);
}

/* Check both monsters' effects after damage, then the target's flip effect. */
int Ov002_TriggerAfterDamageEffects(int player) {
    Ov002BattleCard *attacker = &gOv002_BattleSides[player];
    int other = BATTLE.other;
    Ov002BattleCard *target = &gOv002_BattleSides[1 - player];
    u32 event;
    int trigger;
    FlipEvent flip;

    if (BATTLE.direct != 0) {
        return 1;
    }

    switch (DUEL.battleStepState) {
    case 0:
        if (Ov002_ApplyDuplicateRule1343() != 0) {
            return 0;
        }
        if (Ov002_RecheckReaperDestruction() != 0) {
            return 0;
        }
        event = pack(other, BATTLE.otherSlot, target->id);
        if (target->id == MARSHMALLON && BATTLE.revealedId != 0) {
            Ov002_TryTriggerEffect(event, (u16)target->packed, 0);
        }
        DUEL.battleStepState++;
        return 0;

    case 1:
        event = pack(player, BATTLE.slot, attacker->id);
        trigger = 0;
        switch (attacker->id) {
        case D_D_WARRIOR:
            trigger = 1;
            break;
        case 0x112f:
        case 0x1135:
            if (Ov002_IsBattleCardEffectEnabled(attacker)) {
                Ov002_QueueCardActivation(player, BATTLE.slot, attacker->packed);
                Ov002_QueueCommand((other ? SECOND_PLAYER : 0) | DUEL_CMD_SET_STEEL_SCORPION_COUNT,
                        (u16)BATTLE.otherSlot, 5, 0);
            }
            break;
        case 0x15d9:
        case 0x18e6:
            trigger = target->destroy;
            break;
        case D_D_WARRIOR_LADY:
            if (player != other) {
                trigger = 1;
            }
            break;
        case D_D_ASSAILANT:
            trigger = attacker->destroy != 0 && player != other;
            break;
        case 0x1866:
            trigger = !target->destroy;
            break;
        }
        if (trigger) {
            Ov002_TryTriggerEffect(event, (u16)attacker->packed, 0);
        }

        event = pack(other, BATTLE.otherSlot, target->id);
        trigger = 0;
        switch (target->id) {
        case D_D_WARRIOR:
        case WALL_OF_ILLUSION:
        case 0x14f1:
            trigger = 1;
            break;
        case STEEL_SCORPION:
            if (Ov002_IsBattleCardEffectEnabled(target) &&
                    Ov002_GetSlotType(player, BATTLE.slot) != 7) {
                Ov002_QueueCardActivation(other, BATTLE.otherSlot, target->packed);
                Ov002_QueueCommand((player ? SECOND_PLAYER : 0) | DUEL_CMD_SET_STEEL_SCORPION_COUNT,
                        (u16)BATTLE.slot, 3, 0);
            }
            break;
        case 0x1208:
            if (Ov002_IsBattleCardEffectEnabled(target) &&
                    Ov002_GetSlotType(player, BATTLE.slot) != 2) {
                Ov002_QueueCardActivation(other, BATTLE.otherSlot, target->packed);
                Ov002_QueueAddSlotEffect(BATTLE.player, BATTLE.slot, (u16)target->id, 0x21, 0);
            }
            break;
        case TIMEATER:
            trigger = attacker->destroy != 0 && player != other;
            break;
        case 0x15d9:
        case 0x18e6:
            trigger = attacker->destroy;
            break;
        case D_D_WARRIOR_LADY:
            if (player != other) {
                trigger = 1;
            }
            break;
        case D_D_ASSAILANT:
            trigger = target->destroy != 0 && player != other;
            break;
        case 0x1866:
            trigger = !attacker->destroy;
            break;
        }
        if (trigger) {
            Ov002_TryTriggerEffect(event, (u16)target->packed, 0);
        }
        if (BATTLE.revealedId != 0 && Card_GetFlipKind(BATTLE.revealedId) != 0) {
            flip.bits.copy = target->packed;
            flip.bits.player = other;
            flip.bits.slot = target->slot;
            flip.bits.revealed = 1;
            flip.bits.mode = target->mode;
            flip.bits.unk16 = 0;
            flip.bits.unk17 = 0;
            if (Ov002_CheckPackedEffectActivation(event, (u16)flip.bits.copy, flip.packed)) {
                Ov002_QueueCommand((other ? SECOND_PLAYER : 0) | DUEL_CMD_FLIP_EFFECT,
                        (u16)BATTLE.revealedId, 1, 0);
                Ov002_TryTriggerEffect(event, (u16)target->packed, flip.packed);
            }
        }
        return 1;
    }
    return 1;
}
