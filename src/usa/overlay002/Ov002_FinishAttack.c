#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern char gOv002_Duel_BattlePosition[]; /* Position. */
extern char gOv002_Duel_SlotCounter[]; /* Counter. */
#define POSITION(row, slot) (*(u16 *)(gOv002_Duel_BattlePosition + (row) + SLOT_OFFSET(slot)))
#define COUNTER(row, slot) (*(int *)(gOv002_Duel_SlotCounter + (row) + SLOT_OFFSET(slot)))
#define CARD_AT(row, slot) (((Ov002Player *)((char *)&DUEL + (row)))->slots[slot].card)
#define ENABLED(row, slot) EFFECT_ACTIVE(ACTIVE(row, slot), FLAGS(row, slot))

#define EQUIP_LINK 10

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_CountCounters1439(int player, int slot);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter,
        u16 value);
extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int minFlipKind, int sourceId,
        int other);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern int Ov002_IsLastTurnBattle(void);
extern int Ov002_StartScreenCommand(int command, int args, int second, int third);

/* Check surviving copies and their equipment before returning to attacker selection. */
int Ov002_FinishAttack(int player) {
    Ov002BattleCard *attacker = &gOv002_BattleSides[player];
    int attackerRow = PLAYER_OFFSET(player);
    Ov002BattleCard *target = &gOv002_BattleSides[1 - player];
    int attackerSlot = attacker->slot;
    int otherPlayer = BATTLE.other;
    int attackerPresent = 0;
    int targetPresent;
    int targetRow;

    if (attacker->packed == COPY(CARD_AT(attackerRow, attackerSlot))) {
        if (ACTIVE(attackerRow, attacker->slot) != 0) {
            attackerPresent = 1;
        }
    }
    targetRow = PLAYER_OFFSET(otherPlayer);
    targetPresent = 0;
    if (target->packed == COPY(CARD_AT(targetRow, target->slot))) {
        if (ACTIVE(targetRow, target->slot) != 0) {
            targetPresent = 1;
        }
    }

    switch (DUEL.battleStepState) {
    case 0:
        Ov002_BeginEventGroup();
        if (attackerPresent) {
            if (ENABLED(attackerRow, BATTLE.slot) && (attacker->id == SPEAR_DRAGON ||
                    attacker->id == 0x1993) && Ov002_SlotHasEffect(player, BATTLE.slot,
                    EFFECT_KEY_SWITCH_TO_DEFENCE) && POSITION(attackerRow, BATTLE.slot) == 0) {
                Ov002_QueueCardActivation(player, BATTLE.slot, attacker->packed);
                Ov002_QueueChangePosition(player, BATTLE.slot, 0, 0, attacker->id, 0);
            }
        }
        if (BATTLE.direct == 0 && targetPresent) {
            if (ENABLED(targetRow, BATTLE.otherSlot) && target->id == BIG_SHIELD_GARDNA &&
                    ACTIVE(targetRow, BATTLE.otherSlot) != 0 && POSITION(targetRow,
                    BATTLE.otherSlot) != 0 && Ov002_SlotHasEffect(otherPlayer, BATTLE.otherSlot,
                    target->id)) {
                Ov002_QueueCardActivation(otherPlayer, BATTLE.otherSlot, target->packed);
                Ov002_QueueChangePosition(otherPlayer, BATTLE.otherSlot, 0, 1, target->id, 0);
            }
        }
        if (Ov002_SlotHasEffectKind(otherPlayer, BATTLE.otherSlot, 0x18cd, 4)) {
            Ov002_DestroySlotByCardId(otherPlayer, BATTLE.otherSlot, 1, 0x18cd);
        }
        if (Ov002_SlotHasEffectKind(player, BATTLE.slot, 0x18cd, 4)) {
            Ov002_DestroySlotByCardId(player, BATTLE.slot, 1, 0x18cd);
        }
        switch (attacker->id) {
        case 0x1441:
        case 0x1700:
        case 0x1703:
        case GETSU_FUHMA:
        case RYU_KOKKI:
        case ELEMENTAL_HERO_NEO_BUBBLEMAN:
            if (BATTLE.direct == 0 && targetPresent && Ov002_SlotHasEffect(otherPlayer,
                    BATTLE.otherSlot, attacker->id)) {
                Ov002_TryTriggerEffect(SLOT_TRIGGER(player, BATTLE.slot, attacker->id),
                        (u16)attacker->packed, (u16)((u8)otherPlayer |
                        ((u8)BATTLE.otherSlot << 8)));
            }
            break;
        case 0x1837:
        case 0x1913:
        case 0x1962:
        case 0x19bf:
            if (attackerPresent && ENABLED(attackerRow, BATTLE.slot) && Ov002_SlotHasEffect(player,
                    BATTLE.slot, attacker->id)) {
                if (COUNTER(attackerRow, BATTLE.slot) != 0) {
                    Ov002_TryTriggerEffect(SLOT_TRIGGER(player, BATTLE.slot, attacker->id),
                            (u16)attacker->packed, 0);
                } else {
                    Ov002_DestroySlotByCardId(player, BATTLE.slot, 0, 0);
                }
            }
            break;
        case 0x19c7:
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, attacker->id, attacker->packed)) {
                int sourceSlot = attackerPresent ? BATTLE.slot : NO_EFFECT_SLOT;
                int sourcePlayer = attackerPresent ? player : (attacker->packed & 1);

                Ov002_TryTriggerEffect(SLOT_TRIGGER(sourcePlayer, sourceSlot, attacker->id),
                        (u16)attacker->packed, 0);
            }
            break;
        case SUBMARINEROID:
        case 0x1a7a:
        case ANCIENT_GEAR_ENGINEER:
            if (attackerPresent) {
                Ov002_TryTriggerEffect(SLOT_TRIGGER(player, BATTLE.slot, attacker->id),
                        (u16)attacker->packed, 0);
            }
            break;
        }
        if (attackerPresent) {
            int next = CHAIN(attackerRow, BATTLE.slot);

            if (next) {
                do {
                    Ov002Node *node = &DUEL.nodes[next];
                    int kind = node->kind;

                    next = node->next;
                    if (kind == EQUIP_LINK) {
                        int sourcePlayer = (u8)node->pair;
                        int sourceSlot = (u8)(node->pair >> 8);
                        int id = SLOT(sourcePlayer, sourceSlot).card.id;

                        if (EFFECT_ACTIVE(SLOT(sourcePlayer, sourceSlot).active, SLOT(sourcePlayer,
                                sourceSlot).flags)) {
                            switch (id) {
                            case CYCLONE_BLADE:
                            case ANCIENT_GEAR_FIST:
                            case LIGHT_LASER:
                                Ov002_TryTriggerEffect(SLOT_TRIGGER(sourcePlayer, sourceSlot, id),
                                        (u16)COPY(SLOT(sourcePlayer, sourceSlot).card), 0);
                                break;
                            case 0x143a:
                                if (player == sourcePlayer && BATTLE.direct == 0 &&
                                        player != otherPlayer && targetPresent &&
                                        Ov002_CountCounters1439(otherPlayer, BATTLE.otherSlot)) {
                                    if ((BATTLE.damage[0].target == player &&
                                            BATTLE.damage[0].amount != 0) ||
                                            (BATTLE.damage[1].target == player &&
                                            BATTLE.damage[1].amount != 0)) {
                                        Ov002_QueueCardActivation(sourcePlayer, sourceSlot,
                                                COPY(SLOT(sourcePlayer, sourceSlot).card));
                                        Ov002_QueueAddSlotEffect(otherPlayer, BATTLE.otherSlot, 0x143a,
                                                5, (u16)player);
                                    }
                                }
                                break;
                            }
                        }
                    }
                } while (next);
            }
        }
        {
            int i;

            for (i = 0; i < 2; i++) {
                if (Ov002_IsCardActiveAt(i, FIELD_SLOT, 0x143e)) {
                    int row = PLAYER_OFFSET(i);

                    Ov002_TryTriggerEffect(((((u32)i << 31) & 0x80000000) |
                            (((u32)(i != DUEL.turnPlayer) << 24) & 0x1000000)) |
                            TRIGGER_BITS(0) | (FIELD_SLOT << 16) | 0x143e,
                            (u16)COPY(CARD_AT(row, FIELD_SLOT)), 0);
                }
            }
        }
        if (BATTLE.direct == 0) {
            switch (target->id) {
            case 0x1441:
            case 0x1700:
            case 0x1703:
            case GETSU_FUHMA:
            case RYU_KOKKI:
            case 0x1749:
            case ELEMENTAL_HERO_NEO_BUBBLEMAN:
                if (attackerPresent && Ov002_SlotHasEffect(player, BATTLE.slot, target->id)) {
                    Ov002_TryTriggerEffect(SLOT_TRIGGER(otherPlayer, BATTLE.otherSlot, target->id),
                            (u16)target->packed, (u16)((u8)player | ((u8)BATTLE.slot << 8)));
                }
                break;
            case 0x1837:
            case 0x1913:
            case 0x1962:
            case 0x19bf:
                if (targetPresent && ENABLED(targetRow, BATTLE.otherSlot) &&
                        Ov002_SlotHasEffect(otherPlayer, BATTLE.otherSlot, target->id)) {
                    if (COUNTER(targetRow, BATTLE.otherSlot) != 0) {
                        Ov002_TryTriggerEffect(SLOT_TRIGGER(otherPlayer, BATTLE.otherSlot, target->id),
                                (u16)target->packed, 0);
                    } else {
                        Ov002_DestroySlotByCardId(otherPlayer, BATTLE.otherSlot, 0, 0);
                    }
                }
                break;
            case 0x19c7:
                if (Ov002_SlotHasEffectValue(otherPlayer, PLAYER_EFFECTS, target->id, target->packed)) {
                    int sourceSlot = targetPresent ? BATTLE.otherSlot : NO_EFFECT_SLOT;
                    int sourcePlayer = targetPresent ? otherPlayer : (target->packed & 1);

                    Ov002_TryTriggerEffect(SLOT_TRIGGER(sourcePlayer, sourceSlot, target->id),
                            (u16)target->packed, 0);
                }
                break;
            case SUBMARINEROID:
                if (targetPresent) {
                    Ov002_TryTriggerEffect(SLOT_TRIGGER(otherPlayer, BATTLE.otherSlot, target->id),
                            (u16)target->packed, 0);
                }
                break;
            }
            if (targetPresent) {
                int next = CHAIN(targetRow, BATTLE.otherSlot);

                if (next) {
                    do {
                        Ov002Node *node = &DUEL.nodes[next];
                        int kind = node->kind;

                        next = node->next;
                        if (kind == EQUIP_LINK) {
                            int sourcePlayer = (u8)node->pair;
                            int sourceSlot = (u8)(node->pair >> 8);
                            int id = SLOT(sourcePlayer, sourceSlot).card.id;

                            if (EFFECT_ACTIVE(SLOT(sourcePlayer, sourceSlot).active,
                                    SLOT(sourcePlayer, sourceSlot).flags)) {
                                switch (id) {
                                case ANCIENT_GEAR_FIST:
                                case LIGHT_LASER:
                                    Ov002_TryTriggerEffect(SLOT_TRIGGER(sourcePlayer, sourceSlot, id),
                                            (u16)COPY(SLOT(sourcePlayer, sourceSlot).card), 0);
                                    break;
                                }
                            }
                        }
                    } while (next);
                }
            }
        }
        Ov002_EndEventGroup();
        DUEL.battleStepState++;
        return 0;

    case 1:
        Ov002_QueueCommand(DUEL_CMD_END_BATTLE_CALCULATION, 0, 0, 0);
        if (Ov002_IsLastTurnBattle()) {
            DUEL.battleStep = END_BATTLE;
            DUEL.battleStepState = 0;
            DUEL.endAfterBattle = 0;
            return 0;
        }
        /* An immediate second attack keeps the monster and asks for a new target. */
        if (Ov002_SlotHasEffectKind(player, BATTLE.slot,
                BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING, 4) &&
                !((FLAGS(attackerRow, BATTLE.slot) >> 23) & 1) && Ov002_PassesAttackRestrictions(player,
                BATTLE.slot, 1)) {
            Ov002_QueueAddSlotEffect(player, BATTLE.slot,
                    BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING, 4, 0);
            DUEL.battleStep = CHOOSE_TARGET;
            DUEL.battleStepState = 0;
            BATTLE.replay = 1;
            Ov002_StartScreenCommand(SCREEN_CHOOSE_TARGET, BATTLE.slot, 1 - BATTLE.player, -1);
            return 0;
        }
        DUEL.battleStepState++;
        return 0;
    default:
        DUEL.battleStep = CHOOSE_ATTACKER;
        DUEL.battleStepState = 0;
        return 0;
    }
}
