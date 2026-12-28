#include "../game/ov002_battle.h"
#include "game/card_ids.h"

typedef union {
    u16 stats[2];
    u32 packed;
} BattleStats;

/* Separate labels keep the original loads for the two sides' stats. */
extern int gOv002_BattleSides_Defending[]; /* mode */
extern int gOv002_BattleStats_Attack[]; /* atk */
extern int gOv002_BattleStats_Defense[]; /* def */
extern int gOv002_BattleDestroyed[]; /* destroy */
#define SIDE_FIELD(label, offset) (*(int *)((char *)(label) + (offset)))
#define DESTROYED(side) SIDE_FIELD(gOv002_BattleDestroyed, (side) * (int)sizeof(Ov002BattleCard))
extern int Card_GetFlipKind(int id);
extern int Ov002_HaveBattleParticipantsChanged(void);
extern void Ov002_RefreshBattleStats(int apply); /* Refresh battle stats. */
extern void Ov002_CalculateLiveBattleDamage(int apply); /* Calculate damage and destruction. */
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueAddSlotEffect(
        int player, int slot, unsigned short effectKey, int kindAndParameter, unsigned short value);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* Resolve damage in stages so effects can change the cards before the final comparison. */
int Ov002_ResolveDamageCalculation(int player) {
    int attackerOffset = player * (int)sizeof(Ov002BattleCard);
    int targetOffset = (1 - player) * (int)sizeof(Ov002BattleCard);
    Ov002BattleCard *attacker = (Ov002BattleCard *)((char *)gOv002_BattleSides + attackerOffset);
    Ov002BattleCard *target = (Ov002BattleCard *)((char *)gOv002_BattleSides + targetOffset);
    int other = BATTLE.other;
    BattleStats comparison;
    u16 amounts[2];
    FlipEvent event;

    switch (DUEL.battleStepState) {
    case 0:
        if (Ov002_HaveBattleParticipantsChanged()) {
            DUEL.battleStepState = 10;
            return 0;
        }
        Ov002_RefreshBattleStats(0);
        switch (attacker->id) {
        case 0x1643:
        case 0x1983:
            Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)attacker->id, 2, 0);
            break;
        case 0x1837:
        case 0x1913:
        case 0x1962:
        case 0x19bf:
            Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)attacker->id, 4, 0);
            break;
        case HARPIE_LADY_3:
            if (BATTLE.direct == 0 && player != other) {
                u32 flags = SLOT(player, BATTLE.slot).flags;
                u16 faceUp = SLOT(player, BATTLE.slot).active;

                if (EFFECT_ACTIVE(faceUp, flags)) {
                    Ov002_QueueCardActivation(player, BATTLE.slot, attacker->packed);
                    Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, (u16)attacker->id,
                            (u16)(((u8)((other != DUEL.turnPlayer) + 2) << 4) | 2), 0);
                }
            }
            break;
        case 0x19c7:
            Ov002_AddPlayerEffect(player, (u16)attacker->id, 4, (u16)attacker->packed);
            break;
        }
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, AFTER_THE_STRUGGLE)) {
            Ov002_QueueAddSlotEffect(player, BATTLE.slot, AFTER_THE_STRUGGLE, 2, 0);
        }
        DUEL.battleStepState++;
        return 0;

    case 1:
        if (BATTLE.direct == 0) {
            switch (target->id) {
            case 0x1643:
            case 0x1983:
                Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, (u16)target->id, 2, 0);
                break;
            case 0x1749:
                if (SLOT(other, BATTLE.otherSlot).value != 0) {
                    Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)target->id, 1, 0);
                }
                break;
            case 0x1837:
            case 0x1913:
            case 0x1962:
            case 0x19bf:
                Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, (u16)target->id, 4, 0);
                break;
            case HARPIE_LADY_3:
                if (player != other) {
                    u32 flags = SLOT(other, BATTLE.otherSlot).flags;
                    u16 faceUp = SLOT(other, BATTLE.otherSlot).active;

                    if (EFFECT_ACTIVE(faceUp, flags)) {
                        Ov002_QueueCardActivation(other, BATTLE.otherSlot, target->packed);
                        Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)target->id,
                                (u16)(((u8)((player != DUEL.turnPlayer) + 2) << 4) | 2), 0);
                    }
                }
                break;
            case 0x19c7:
                Ov002_AddPlayerEffect(other, (u16)target->id, 4, (u16)target->packed);
                break;
            }
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, AFTER_THE_STRUGGLE)) {
                Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, AFTER_THE_STRUGGLE, 2, 0);
            }
        }
        switch (BATTLE.direct) {
        case 0:
            switch (target->id) {
            case REFLECT_BOUNDER:
                if (target->mode == 0 && player != other) {
                    Ov002Slot *targetSlot = &SLOT(other, BATTLE.otherSlot);

                    Ov002_TryTriggerEffect(SLOT_TRIGGER(other, BATTLE.otherSlot, target->id),
                            (u16)COPY(targetSlot->card), 0);
                }
                break;
            }
            break;
        }
        DUEL.battleStepState++;
        return 0;

    case 2:
        if (Ov002_HaveBattleParticipantsChanged()) {
            DUEL.battleStep = FINISH_ATTACK;
            DUEL.battleStepState = 0;
            return 0;
        }
        Ov002_QueueCommand((u16)((BATTLE.player ? SECOND_PLAYER : 0) |
                DUEL_CMD_CALCULATE_BATTLE_DAMAGE),
                (u16)BATTLE.sides[0].id, (u16)BATTLE.sides[1].id, 0);
        Ov002_RefreshBattleStats(2);
        if (BATTLE.shortRoute == 0) {
            comparison.stats[0] = SIDE_FIELD(gOv002_BattleStats_Attack, attackerOffset);
            comparison.stats[1] = SIDE_FIELD(gOv002_BattleSides_Defending, targetOffset)
                                    ? SIDE_FIELD(gOv002_BattleStats_Defense, targetOffset)
                                    : SIDE_FIELD(gOv002_BattleStats_Attack, targetOffset);
            if (BATTLE.direct == 0) {
                if (attacker->id == KINETIC_SOLDIER || attacker->id == 0x14cc ||
                        attacker->id == 0x152d) {
                    Ov002_TryTriggerEffect(STAT_TRIGGER(player, BATTLE.slot, attacker->id),
                            (u16)attacker->packed, comparison.packed);
                }
                if (target->id == KINETIC_SOLDIER || target->id == 0x14cc) {
                    Ov002_TryTriggerEffect(STAT_TRIGGER(other, BATTLE.otherSlot, target->id),
                            (u16)target->packed, comparison.packed);
                }
            }
            Ov002_RecordEvent(EVENT_CALCULATE_DAMAGE, comparison.packed);
        }
        DUEL.battleStepState++;
        return 0;

    case 3:
        if (Ov002_HaveBattleParticipantsChanged()) {
            DUEL.battleStep = FINISH_ATTACK;
            DUEL.battleStepState = 0;
            return 0;
        }
        Ov002_RefreshBattleStats(1);
        DUEL.battleStepState++;
        return 0;

    case 4:
        /* Final stats are ready. Record both pending hits and destruction flags. */
        Ov002_CalculateLiveBattleDamage(1);
        DUEL.battleStepState++;
        return 0;

    case 5: {
        int i, j;

        /* Match hits to slots because an effect can redirect the damage. */
        for (i = 0; i < 2; i++) {
            amounts[i] = 0;
            for (j = 0; j < 2; j++) {
                if (BATTLE.damage[j].target == BATTLE.sides[i].player &&
                        BATTLE.damage[j].targetSlot == BATTLE.sides[i].slot &&
                        BATTLE.damage[j].amount != 0) {
                    amounts[i] = BATTLE.damage[j].amount > MAX_DAMAGE
                                     ? MAX_DAMAGE : BATTLE.damage[j].amount;
                }
            }
        }
        {
            int secondHit = amounts[1] != 0;
            int firstHit = amounts[0] != 0;
            u16 command = (BATTLE.player ? SECOND_PLAYER : 0) | DUEL_CMD_SHOW_BATTLE_DAMAGE;
            u8 firstFlags = (BATTLE.sides[0].mode & 1) | ((BATTLE.sides[0].destroy & 1) << 1) |
                    (firstHit << 2);
            u8 secondFlags = (BATTLE.sides[1].mode & 1) | ((BATTLE.sides[1].destroy & 1) << 1) |
                    (secondHit << 2);

            Ov002_QueueCommand(command, amounts[0], amounts[1], (u16)(firstFlags |
                    (secondFlags << 8)));
        }
        DUEL.battleStepState++;
        return 0;
    }

    case 6: {
        int i, j;

        if (DESTROYED(BATTLE.player) != 0) {
            switch (attacker->id) {
            case SLATE_WARRIOR:
            case ELECTROMAGNETIC_BAGWORM:
            case RIGRAS_LEEVER:
            case 0x1a94:
                Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, (u16)attacker->id, 4, 0);
                break;
            case 0x1a95:
                for (i = 0; i < 2; i++) {
                    for (j = 0; j <= FIELD_SLOT; j++) {
                        if (Ov002_GetSlotLinkKind(i, j, BATTLE.player, BATTLE.slot)) {
                            Ov002_QueueAddSlotEffect(i, j, (u16)attacker->id, 4,
                                    (u16)attacker->packed);
                        }
                    }
                }
                break;
            }
        }
        if (DESTROYED(1 - BATTLE.player) != 0) {
            switch (target->id) {
            case SLATE_WARRIOR:
            case ELECTROMAGNETIC_BAGWORM:
            case RIGRAS_LEEVER:
            case 0x1a94:
                Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)target->id, 4, 0);
                break;
            case 0x1a95:
                for (i = 0; i < 2; i++) {
                    for (j = 0; j <= FIELD_SLOT; j++) {
                        if (Ov002_GetSlotLinkKind(i, j, BATTLE.other, BATTLE.otherSlot)) {
                            Ov002_QueueAddSlotEffect(i, j, (u16)target->id, 4, (u16)target->packed);
                        }
                    }
                }
                break;
            }
        }
        if (DESTROYED(BATTLE.player) != 0) {
            Ov002_QueueCommand((u16)((BATTLE.player ? SECOND_PLAYER : 0) |
                    DUEL_CMD_SAVE_BATTLE_SLOT),
                    (u16)BATTLE.slot, 0, 0);
        }
        if (DESTROYED(1 - BATTLE.player) != 0) {
            Ov002_QueueCommand((u16)((BATTLE.other ? SECOND_PLAYER : 0) |
                    DUEL_CMD_SAVE_BATTLE_SLOT),
                    (u16)BATTLE.otherSlot, 1, 0);
        }
        return 1;
    }

    case 10:
        /* A revealed monster can still flip even if the battle was interrupted. */
        if (BATTLE.revealedId != 0 && Card_GetFlipKind(BATTLE.revealedId)) {
            event.bits.copy = target->packed;
            event.bits.player = other;
            event.bits.slot = target->slot;
            event.bits.revealed = 1;
            event.bits.mode = target->mode;
            event.bits.unk16 = 0;
            event.bits.unk17 = 0;
            /* Reading through the address keeps the original packed load. */
            Ov002_TryTriggerEffect(CARD_TRIGGER(AFTER_DAMAGE_TRIGGER, other, BATTLE.otherSlot,
                    target->id), (u16)target->packed, *(u32 *)&event);
        }
        DUEL.battleStep = FINISH_ATTACK;
        DUEL.battleStepState = 0;
        return 0;
    default:
        return 1;
    }
}
