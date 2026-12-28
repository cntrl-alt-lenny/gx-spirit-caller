#include "../game/ov002_effect.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern Ov002Slot gOv002_SavedBattleSlots, gOv002_SavedTargetSlot;
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_BattleSlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *card);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_GoesToGrave(int copy);
extern void Ov002_QueueAddSlotEffect(
        int player, int slot, unsigned short effectKey, int kindAndParameter, unsigned short value);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_SendBattleDestroyedMonster(Ov002Slot *saved, u32 event);
extern int Ov002_QueueDestroyCardInBattleBuffer(Ov002Effect *effect, int battleSide);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern int Ov002_HasFaceUpNonLightMonster(int player);

/* Resolve destroyed monsters from the saved slots. Surviving effects use the live field. */
int Ov002_ResolveBattleDestruction(int player) {
    int shuffleMask, i;
    int other = BATTLE.other;
    Ov002BattleCard *attacker;
    Ov002BattleCard *target;
    Ov002Slot *attackerSlot, *targetSlot;
    int attackerDestroyed, targetDestroyed, attackerPresent, targetPresent;
    int attackerRow, targetRow;
    int oppositeSide = 1 - player;

    attacker = &gOv002_BattleSides[player];
    target = &gOv002_BattleSides[oppositeSide];

    switch (attacker->destroy) {
    default:
        attackerSlot = &gOv002_SavedBattleSlots;
        break;
    case 0:
        attackerSlot = &DUEL.players[player & 1].slots[attacker->slot];
        break;
    }
    if (target->destroy) {
        targetSlot = &gOv002_SavedTargetSlot;
    } else {
        targetSlot = &DUEL.players[other & 1].slots[target->slot];
    }
    attackerDestroyed = 0;
    if (!attacker->destroyByEffect && attacker->destroy && BATTLE.savedSlots[0].card.id) {
        attackerDestroyed = 1;
    }
    targetDestroyed = 0;
    if (!target->destroyByEffect && target->destroy && BATTLE.savedSlots[1].card.id) {
        targetDestroyed = 1;
    }
    attackerPresent = 0;
    attackerRow = PLAYER_OFFSET(player);
    if (attacker->packed == COPY(DUEL.players[player & 1].slots[attacker->slot].card)) {
        if (ACTIVE(attackerRow, attacker->slot) != 0) {
            attackerPresent = 1;
        }
    }
    targetPresent = 0;
    targetRow = PLAYER_OFFSET(other);
    if (target->packed == COPY(DUEL.players[other & 1].slots[target->slot].card)) {
        if (ACTIVE(targetRow, target->slot) != 0) {
            targetPresent = 1;
        }
    }
    if (BATTLE.direct) {
        return 1;
    }

    switch (DUEL.battleStepState) {
    case 0:
        if (Ov002_IsBattleCardEffectEnabled(attacker)) {
            switch (attacker->id) {
            case THUNDER_NYAN_NYAN:
                if (Ov002_HasFaceUpNonLightMonster(player)) {
                    attacker->destroyByEffect = 1;
                }
                break;
            case MYSTICAL_BEAST_SERKET:
                if (!Ov002_CountFaceUpCardsOf(player, CATHEDRAL_OF_NOBLES)) {
                    attacker->destroyByEffect = 1;
                }
                break;
            }
        }
        if (Ov002_IsBattleCardEffectEnabled(target)) {
            switch (target->id) {
            case THUNDER_NYAN_NYAN:
                if (Ov002_HasFaceUpNonLightMonster(other)) {
                    target->destroyByEffect = 1;
                }
                break;
            case MYSTICAL_BEAST_SERKET:
                if (!Ov002_CountFaceUpCardsOf(other, CATHEDRAL_OF_NOBLES)) {
                    target->destroyByEffect = 1;
                }
                break;
            }
        }
        DUEL.battleStepState++;
        return 0;

    case 1:
        if (attackerDestroyed && !Ov002_IsCardProhibited(attacker->id, attacker->packed) &&
                !Ov002_SlotHasEffectValue(DUEL.turnPlayer, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION,
                attacker->packed)) {
            switch (attacker->id) {
            case 0x1836:
                Ov002_AddPlayerEffect(player, (u16)attacker->id, 1, (u16)attacker->packed);
                break;
            }
        }
        if (attackerDestroyed) {
            switch (target->id) {
            case INSECT_QUEEN:
                if (targetPresent) {
                    Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, (u16)target->id, 1, 0);
                }
                break;
            case 0x12a6:
                if (targetPresent && Card_IsMonster(attacker->id)) {
                    Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, 0x12a6, 2, (u16)(other +
                            attacker->packed * 2));
                }
                break;
            case 0x1415:
                if (Ov002_IsBattleCardEffectEnabled(target)) {
                    Ov002_AddPlayerEffect(other, 0x1415, 1, (u16)(COPY(attackerSlot->card)));
                }
                break;
            case ZOMBYRA_THE_DARK:
                if (targetPresent && Ov002_IsBattleCardEffectEnabled(target)) {
                    Ov002_QueueCardActivation(other, BATTLE.otherSlot, target->packed);
                    Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, (u16)target->id, 3, 0);
                }
                break;
            case 0x1529:
                if (Ov002_GetSlotCounterBelowLimit(other, BATTLE.otherSlot) < 2) {
                    Ov002_QueueCardActivation(other, BATTLE.otherSlot, target->packed);
                    Ov002_QueueIncrementOrResetSlotCounter(other, BATTLE.otherSlot, 1);
                }
                break;
            case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
            case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
            case MYSTIC_SWORDSMAN_LV2:
            case MYSTIC_SWORDSMAN_LV4:
            case ARMED_DRAGON_LV5:
                if (targetPresent) {
                    Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, EFFECT_KEY_LEVEL_UP,
                            2, 0);
                }
                break;
            case 0x1adc:
                if (targetPresent) {
                    Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, EFFECT_KEY_LEVEL_UP,
                            (u16)(((u8)((DUEL.turnPlayer == other) + 1) << 4) | 2), 0);
                }
                break;
            case 0x1add:
                if (targetPresent && attacker->effectSuppression) {
                    Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, EFFECT_KEY_LEVEL_UP,
                            (u16)(((u8)((DUEL.turnPlayer == other) + 1) << 4) | 2), 0);
                }
                break;
            }
        }
        if (targetDestroyed && !Ov002_IsCardProhibited(target->id, target->packed) &&
                !Ov002_SlotHasEffectValue(DUEL.turnPlayer, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION,
                target->packed)) {
            switch (target->id) {
            case 0x1836:
                if (!BATTLE.revealedId) {
                    Ov002_AddPlayerEffect(other, (u16)target->id, 1, (u16)target->packed);
                }
                break;
            }
        }
        if (targetDestroyed) {
            switch (attacker->id) {
            case INSECT_QUEEN:
                if (attackerPresent) {
                    Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)attacker->id, 1, 0);
                }
                break;
            case 0x12a6:
                if (attackerPresent && Card_IsMonster(target->id)) {
                    Ov002_QueueAddSlotEffect(player, BATTLE.slot, 0x12a6, 2, (u16)(player +
                            target->packed * 2));
                }
                break;
            case 0x1415:
                if (Ov002_IsBattleCardEffectEnabled(attacker)) {
                    Ov002_AddPlayerEffect(player, 0x1415, 1, (u16)(COPY(targetSlot->card)));
                }
                break;
            case ZOMBYRA_THE_DARK:
                if (attackerPresent && Ov002_IsBattleCardEffectEnabled(attacker)) {
                    Ov002_QueueCardActivation(player, BATTLE.slot, attacker->packed);
                    Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)attacker->id, 3, 0);
                }
                break;
            case 0x1529:
                if (Ov002_GetSlotCounterBelowLimit(player, BATTLE.slot) < 2) {
                    Ov002_QueueCardActivation(player, BATTLE.slot, attacker->packed);
                    Ov002_QueueIncrementOrResetSlotCounter(player, BATTLE.slot, 1);
                }
                break;
            case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
            case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
            case MYSTIC_SWORDSMAN_LV2:
            case MYSTIC_SWORDSMAN_LV4:
            case ARMED_DRAGON_LV5:
                if (attackerPresent) {
                    Ov002_QueueAddSlotEffect(player, BATTLE.slot, EFFECT_KEY_LEVEL_UP, 2,
                            0);
                }
                break;
            case 0x1adc:
                if (attackerPresent) {
                    Ov002_QueueAddSlotEffect(player, BATTLE.slot, EFFECT_KEY_LEVEL_UP,
                            (u16)(((u8)((DUEL.turnPlayer == player) + 1) << 4) | 2), 0);
                }
                break;
            case 0x1add:
                if (attackerPresent && target->effectSuppression) {
                    Ov002_QueueAddSlotEffect(player, BATTLE.slot, EFFECT_KEY_LEVEL_UP,
                            (u16)(((u8)((DUEL.turnPlayer == player) + 1) << 4) | 2), 0);
                }
                break;
            }
        }
        DUEL.battleStepState++;
        return 0;

    case 2: {
        Ov002_BeginEventGroup();
        shuffleMask = 0;
        /* Send the attacker before checking the target's destruction triggers. */
        if (attacker->destroyByEffect) {
            if (attacker->destroy) {
                Ov002Effect request = {0};

                request.player = (u16)player;
                Ov002_QueueDestroyCardInBattleBuffer(&request, 0);
            } else {
                Ov002_DestroySlotByCardId(player, attacker->slot, 0, 0);
            }
        } else if (attackerDestroyed) {
            SlotDepartureEvent event = {0};
            int triggerMonster;

            event.copy = attacker->packed;
            event.sourcePlayer = other;
            event.controller = player;
            event.slot = attacker->slot;
            event.faceUp = 1;
            event.battlePosition = attacker->mode;
            event.countsAsDestroyed = 1;
            event.battleLoss = 1;
            event.destination = GRAVE;
            if (Card_IsToken(attacker->id) || (attacker->id == DARK_MAGICIAN_OF_CHAOS &&
                    Ov002_IsBattleCardEffectEnabled(attacker)) ||
                            !Ov002_GoesToGrave(attacker->packed)) {
                event.destination = REMOVED;
            }
            if (Ov002_IsBattleCardEffectEnabled(target)) {
                switch (target->id) {
                case DARK_MAGICIAN_OF_CHAOS:
                    event.destination = REMOVED;
                    break;
                case MYSTICAL_BEAST_SERKET:
                case 0x14b7:
                    if (targetPresent) {
                        event.destination = REMOVED;
                    }
                    break;
                case 0x15d9:
                case 0x18e6:
                    if (Ov002_SlotHasEffectValue(other, PLAYER_EFFECTS, target->id,
                            target->packed)) {
                        event.destination = REMOVED;
                    }
                    break;
                case 0x1ade:
                    if (targetPresent && Ov002_SlotHasEffect(other, BATTLE.otherSlot, target->id)) {
                        event.destination = REMOVED;
                    }
                    break;
                }
            }
            if (!Card_IsToken(attacker->id) && Ov002_CountActiveCards(0x1797)) {
                event.destination = DECK;
                shuffleMask |= 1 << (event.copy & 1);
            }
            Ov002_SendBattleDestroyedMonster(attackerSlot, event.raw);
            triggerMonster = 0;
            switch (target->id) {
            case MYSTICAL_BEAST_SERKET:
            case 0x1520:
            case 0x1592:
            case 0x158f:
            case 0x164d:
            case INFERNO:
            case 0x1704:
            case 0x170b:
            case 0x172a:
            case 0x172b:
            case 0x174a:
            case 0x174b:
            case 0x1791:
            case 0x1792:
            case 0x18ae:
            case ELEMENTAL_HERO_FLAME_WINGMAN:
            case 0x193b:
            case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
            case HYDROGEDDON:
            case ELEMENTAL_HERO_STEAM_HEALER:
            case HAMON_LORD_OF_STRIKING_THUNDER:
            case 0x19d3:
            case 0x1a23:
                triggerMonster = targetPresent;
                break;
            case 0x15dc:
            case 0x16c6:
            case 0x17c7:
            case 0x17c8:
            case 0x1a1c:
            case 0x1aad:
            case CYBERDARK_KEEL:
            case 0x1b2d:
            case MASKED_CHOPPER:
                triggerMonster = 1;
                break;
            case 0x1a95:
                if (targetPresent && event.destination == GRAVE &&
                        Ov002_IsBattleCardEffectEnabled(target) &&
                        Ov002_BattleSlotHasEffect(player, attacker->slot, 0x1a90)) {
                    Ov002_QueueAddSlotEffect(other, target->slot, (u16)target->id, 2,
                            (u16)attacker->packed);
                }
                break;
            }
            if (triggerMonster) {
                Ov002_TryTriggerEffect((((u32)target->player << 31) & 0x80000000) |
                        DESTRUCTION_TRIGGER | ((target->slot << 16) & 0x1f0000) | (u16)target->id,
                        (u16)target->packed, event.raw);
            }
            if (targetPresent) {
                u16 link = CHAIN(targetRow, BATTLE.otherSlot);

                if (link) {
                    do {
                        Ov002Node *node = &DUEL.nodes[link];
                        int kind = node->kind;

                        link = node->next;
                        switch (kind) {
                        case 10:
                        case 11: {
                            int sourcePlayer = (u8)node->pair;
                            int sourceSlot = (u8)(node->pair >> 8);
                            int id = DUEL.players[sourcePlayer & 1].slots[sourceSlot].card.id;
                            Ov002Player *field = &DUEL.players[sourcePlayer & 1];

                            if (EFFECT_ACTIVE(field->slots[sourceSlot].active,
                                    field->slots[sourceSlot].flags)) {
                                int trigger = 0;

                                switch (id) {
                                case 0x15d1:
                                    trigger = (player != sourcePlayer &&
                                            !Ov002_SlotHasEffect(sourcePlayer,
                                                    sourceSlot, EFFECT_KEY_UNION_REPLACE));
                                    break;
                                case 0x15d5:
                                    trigger = (kind == 11 && !Ov002_SlotHasEffect(sourcePlayer,
                                            sourceSlot, EFFECT_KEY_UNION_REPLACE));
                                    break;
                                case 0x18d0:
                                case D_CHAIN:
                                    trigger = (player != sourcePlayer &&
                                            event.destination == GRAVE);
                                    break;
                                case ARMED_CHANGER:
                                    trigger = 1;
                                    break;
                                }
                                if (trigger) {
                                    Ov002_TryTriggerEffect((((u32)sourcePlayer << 31) & 0x80000000) |
                                            DESTRUCTION_TRIGGER | ((sourceSlot << 16) & 0x1f0000) |
                                            (u16)field->slots[sourceSlot].card.id,
                                            (u16)COPY(field->slots[sourceSlot].card),
                                            event.raw);
                                }
                            }
                        }
                        }
                    } while (link);
                }
            }
        }

        /* Check the attacker's triggers before sending the target. */
        if (target->destroyByEffect) {
            if (target->destroy) {
                Ov002Effect request = {0};

                request.player = (u16)other;
                Ov002_QueueDestroyCardInBattleBuffer(&request, 1);
            } else {
                Ov002_DestroySlotByCardId(other, target->slot, 0, 0);
            }
        } else if (targetDestroyed) {
            SlotDepartureEvent event = {0};
            int triggerMonster;

            event.copy = target->packed;
            event.sourcePlayer = player;
            event.controller = other;
            event.slot = target->slot;
            event.faceUp = 1;
            event.battlePosition = target->mode;
            event.countsAsDestroyed = 1;
            event.battleLoss = 1;
            event.destination = GRAVE;
            if (Card_IsToken(target->id) || (target->id == DARK_MAGICIAN_OF_CHAOS &&
                    Ov002_IsBattleCardEffectEnabled(target)) ||
                            !Ov002_GoesToGrave(target->packed)) {
                event.destination = REMOVED;
            }
            if (Ov002_IsBattleCardEffectEnabled(attacker)) {
                switch (attacker->id) {
                case DARK_MAGICIAN_OF_CHAOS:
                    event.destination = REMOVED;
                    break;
                case MYSTICAL_BEAST_SERKET:
                case 0x14b7:
                    if (attackerPresent) {
                        event.destination = REMOVED;
                    }
                    break;
                case 0x15d9:
                case 0x18e6:
                    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, attacker->id,
                            attacker->packed)) {
                        event.destination = REMOVED;
                    }
                    break;
                case 0x1ade:
                    if (attackerPresent && Ov002_SlotHasEffect(player, BATTLE.slot, attacker->id)) {
                        event.destination = REMOVED;
                    }
                    break;
                }
            }
            if (!Card_IsToken(target->id) && Ov002_CountActiveCards(0x1797)) {
                event.destination = DECK;
                shuffleMask |= 1 << (event.copy & 1);
            }
            triggerMonster = 0;
            switch (attacker->id) {
            case MYSTICAL_BEAST_SERKET:
            case 0x1520:
            case 0x1592:
            case 0x158f:
            case SHINATO_KING_OF_A_HIGHER_PLANE:
            case 0x164d:
            case INFERNO:
            case 0x1704:
            case 0x170b:
            case 0x172a:
            case 0x172b:
            case 0x174a:
            case 0x174b:
            case 0x178d:
            case 0x1791:
            case 0x1792:
            case 0x18ae:
            case ELEMENTAL_HERO_FLAME_WINGMAN:
            case 0x193b:
            case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
            case HYDROGEDDON:
            case ELEMENTAL_HERO_STEAM_HEALER:
            case HAMON_LORD_OF_STRIKING_THUNDER:
            case 0x19d3:
            case 0x1a23:
                triggerMonster = attackerPresent;
                break;
            case 0x15dc:
            case 0x16c6:
            case 0x17c7:
            case 0x17c8:
            case 0x1a1c:
            case 0x1aad:
            case CYBERDARK_KEEL:
            case 0x1b2d:
            case MASKED_CHOPPER:
                triggerMonster = 1;
                break;
            case 0x1a95:
                if (attackerPresent && event.destination == GRAVE &&
                        Ov002_IsBattleCardEffectEnabled(attacker) &&
                                Ov002_BattleSlotHasEffect(other, target->slot,
                        0x1a90)) {
                    Ov002_QueueAddSlotEffect(player, attacker->slot, (u16)attacker->id, 2,
                            (u16)target->packed);
                }
                break;
            }
            if (triggerMonster) {
                Ov002_TryTriggerEffect((((u32)attacker->player << 31) & 0x80000000) |
                        DESTRUCTION_TRIGGER | ((attacker->slot << 16) & 0x1f0000) |
                        (u16)attacker->id, (u16)attacker->packed, event.raw);
            }
            if (attackerPresent) {
                u16 link = CHAIN(attackerRow, BATTLE.slot);

                if (link) {
                    do {
                        Ov002Node *node = &DUEL.nodes[link];
                        int kind = node->kind;

                        link = node->next;
                        switch (kind) {
                        case 10:
                        case 11: {
                            u8 sourcePlayer = (u8)node->pair;
                            u8 sourceSlot = (u8)(node->pair >> 8);
                            Ov002Slot *card =
                                    (Ov002Slot *)((char *)(&DUEL.players[sourcePlayer & 1]) +
                                    SLOT_OFFSET(sourceSlot) + 0x30);
                            int id = card->card.id;

                            if (EFFECT_ACTIVE(card->active, card->flags)) {
                                int trigger = 0;

                                switch (id) {
                                case 0x15d1:
                                    trigger = (other != sourcePlayer &&
                                            !Ov002_SlotHasEffect(sourcePlayer,
                                                    sourceSlot, EFFECT_KEY_UNION_REPLACE));
                                    break;
                                case 0x15d5:
                                    trigger = (kind == 11 && !Ov002_SlotHasEffect(sourcePlayer,
                                            sourceSlot, EFFECT_KEY_UNION_REPLACE));
                                    break;
                                case 0x18d0:
                                case D_CHAIN:
                                    trigger = (other != sourcePlayer && event.destination == GRAVE);
                                    break;
                                case ARMED_CHANGER:
                                    trigger = 1;
                                    break;
                                case 0x19d8:
                                    if (target->level >= 5) {
                                        Ov002_QueueAddSlotEffect(sourcePlayer, sourceSlot, (u16)id,
                                                1,
                                                0);
                                    }
                                    break;
                                }
                                if (trigger) {
                                    card = (Ov002Slot *)(
                                            (char *)DUEL.players[sourcePlayer & 1].slots +
                                            SLOT_OFFSET(sourceSlot));
                                    Ov002_TryTriggerEffect((((u32)sourcePlayer << 31) & 0x80000000) |
                                            DESTRUCTION_TRIGGER | ((sourceSlot << 16) & 0x1f0000) |
                                            (u16)card->card.id, (u16)(COPY(card->card)),
                                            event.raw);
                                }
                            }
                        }
                        }
                    } while (link);
                }
            }
            Ov002_SendBattleDestroyedMonster(targetSlot, event.raw);
        }
        {
            for (i = 0; i < 2; i++) {
                int sourcePlayer = DUEL.turnPlayer ^ i;
                int j;
                Ov002Slot *card = &DUEL.players[sourcePlayer & 1].slots[FIRST_BACK_ROW];

                for (j = FIRST_BACK_ROW; j < FIELD_SLOT; card++, j++) {
                    if (card->card.id &&
                            Ov002_SlotHasEffect(sourcePlayer, j, EFFECT_KEY_UNION_REPLACE)) {
                        Ov002_DestroySlotByCardId(sourcePlayer, j, 0, card->card.id);
                    }
                }
            }
        }
        if (attackerPresent && attacker->atk < target->def && target->mode &&
                Ov002_IsBattleCardEffectEnabled(target)) {
            int destroyAttacker = 0;

            switch (target->id) {
            case 0x152c:
                destroyAttacker = BATTLE.revealedId > 0;
                break;
            case 0x1658:
            case 0x1751:
                destroyAttacker = player != other;
                break;
            case DES_KANGAROO:
                destroyAttacker = 1;
                break;
            }
            if (destroyAttacker) {
                Ov002_QueueCardActivation(other, BATTLE.otherSlot, target->packed);
                Ov002_DestroySlotByCardId(player, BATTLE.slot, 1, target->id);
            }
        }
        if (attackerPresent && Ov002_SlotHasEffect(player, BATTLE.slot, DESTRUCTION_PUNCH)) {
            Ov002_QueueShowCardEffect(oppositeSide, DESTRUCTION_PUNCH);
            Ov002_DestroySlotByCardId(player, BATTLE.slot, 1, DESTRUCTION_PUNCH);
        }
        if (attackerPresent && Ov002_SlotHasEffect(player, BATTLE.slot,
                CONTINUOUS_DESTRUCTION_PUNCH)) {
            Ov002_QueueShowCardEffect(oppositeSide, CONTINUOUS_DESTRUCTION_PUNCH);
            Ov002_DestroySlotByCardId(player, BATTLE.slot, 1, CONTINUOUS_DESTRUCTION_PUNCH);
        }
        if (attackerPresent && Ov002_SlotHasEffect(player, BATTLE.slot, CROSS_COUNTER)) {
            Ov002_QueueShowCardEffect(oppositeSide, CROSS_COUNTER);
            Ov002_DestroySlotByCardId(player, BATTLE.slot, 1, CROSS_COUNTER);
        }
        if (Ov002_SlotHasEffect(other, BATTLE.otherSlot, 0x1140) && targetPresent) {
            Ov002_QueueCardActivation(player, BATTLE.slot, attacker->packed);
            Ov002_DestroySlotByCardId(other, BATTLE.otherSlot, 1, attacker->id);
        }
        if (shuffleMask) {
            if (shuffleMask & (1 << player)) {
                Ov002_QueueDeckShuffle(player);
            }
            if (shuffleMask & (1 << other)) {
                Ov002_QueueDeckShuffle(other);
            }
        }
        Ov002_EndEventGroup();
        DUEL.battleStepState++;
        return 0;
    }
    }
    return 1;
}
