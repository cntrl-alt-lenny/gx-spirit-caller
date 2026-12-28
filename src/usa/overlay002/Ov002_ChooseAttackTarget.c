#include "../game/ov002_prompt.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

#define DIRECT_SLOT 5
enum { MSG_REPLAY = 0xdf, MSG_DIRECT_ATTACK = 0xe1 };
enum {
    READ_DIRECT_CHOICE = 2,
    CHOOSE_MONSTER,
    READ_MONSTER_CHOICE,
    DECLARE_ATTACK,
    READ_DIRECT_REPLY = 10,
    READ_TARGET_REPLY
};

extern int Ov002_AskYesNo(int text);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountFaceUpCards(int cardId);
extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);
extern int Ov002_CountAttackTargets(int player, int slot);
extern int Ov002_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int Ov002_GetDirectAttackEffectMode(int player, int slot, int includeOwn);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern void Ov002_StartKind9CardSelection(int filter);
extern int Ov002_CanFinishAttacking(int player);
extern int Ov002_CanDeclineAttackReplay(int player, int slot);
extern void Ov002_CancelAttackSelection(int player, int slot);
extern int Ov002_FilterAttackTarget(int player, int area, int index);
extern int Ov002_FindLastTurnDefender(int player);
extern int Ov002_IsLastTurnBattle(void);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern int Ov002_AiChooseAttackTarget(int player, int attackerSlot, int checkCost, int mandatory);

/* Choose a target or attack directly. Some effects give the choice to the opponent. */
int Ov002_ChooseAttackTarget(int player) {
    int other = 1 - player;
    int state;
    int slot;
    int cardId, fieldPlayer, canCancel, lastTurnTarget;

    BATTLE.other = other;
    state = DUEL.battleStepState;
    switch (state) {
    case 0:
        if (BATTLE.replay) {
            if (Ov002_CanDeclineAttackReplay(player, BATTLE.slot) == 0) {
                DUEL.dialogResult = 1;
            } else if (gOv002_PlayerTypes[player] == COMPUTER) {
                DUEL.dialogResult = Ov002_AiChooseAttackTarget(player, BATTLE.slot, 0, 0);
            } else {
                Ov002_AskYesNo(MSG_REPLAY);
            }
            DUEL.battleStepState++;
            return 0;
        }
        DUEL.battleStepState = state + 1;
        /* Fall through. */
    case 1:
        if (BATTLE.replay && DUEL.dialogResult == 0) {
            Ov002_CancelAttackSelection(player, BATTLE.slot);
            return 0;
        }
        if (Ov002_CanAttackDirectlyWithoutBlockers(player, BATTLE.slot) != 0) {
            BATTLE.direct = 1;
            DUEL.battleStepState = DECLARE_ATTACK;
            return 0;
        }
        if (Ov002_IsLastTurnBattle() != 0) {
            lastTurnTarget = Ov002_FindLastTurnDefender(other);
            Ov002_AddPlayerEffect(player, LAST_TURN, 4, 0);
            if (lastTurnTarget >= 0) {
                BATTLE.otherSlot = lastTurnTarget;
                DUEL.battleStepState = DECLARE_ATTACK;
                return 0;
            }
            DUEL.battleStep = CHOOSE_ATTACKER;
            DUEL.battleStepState = 0;
            return 0;
        }
        if (Ov002_IsUnaffectedBySpell(player, BATTLE.slot, 1) == 0 &&
            Ov002_CountFaceUpMonstersLinkedToId(other, RING_OF_MAGNETISM) > 0) {
            Ov002_QueueShowActiveCardEffects(other, RING_OF_MAGNETISM);
            if (Ov002_CountFaceUpMonstersLinkedToId(other, RING_OF_MAGNETISM) == 1) {
                for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                    if (Ov002_CountEnabledSlotLinksById(other, slot, RING_OF_MAGNETISM) != 0) {
                        break;
                    }
                }
                BATTLE.otherSlot = slot;
                DUEL.battleStepState = DECLARE_ATTACK;
                return 0;
            }
            DUEL.battleStepState = CHOOSE_MONSTER;
            return 0;
        }
        switch (Ov002_GetDirectAttackEffectMode(player, BATTLE.slot, 1)) {
        case 2:
            BATTLE.direct = 1;
            DUEL.battleStepState = DECLARE_ATTACK;
            return 0;
        case 1:
            if (Ov002_CountAttackTargets(player, BATTLE.slot) != 0) {
                if (Ov002_CountActiveCardsOf(other, PATRICIAN_OF_DARKNESS, -1) != 0) {
                    Ov002_QueueShowActiveCardEffects(other, PATRICIAN_OF_DARKNESS);
                    Ov002_RequestCardPrompt(other, EFFECT_KEY_OPPONENT_CHOICE);
                    DUEL.battleStepState = READ_DIRECT_REPLY;
                    return 0;
                }
                if (Ov002_CountFaceUpCards(0x1443) != 0) {
                    fieldPlayer = Ov002_IsCardActiveAt(1, FIELD_SLOT, 0x1443);
                    {
                        Ov002CardWord *fieldSpell =
                                &DUEL.players[fieldPlayer & 1].slots[FIELD_SLOT].card;

                        Ov002_QueueCardActivation(fieldPlayer, FIELD_SLOT, COPY_AT(fieldSpell));
                    }
                    Ov002_RequestCardPrompt(other, EFFECT_KEY_OPPONENT_CHOICE);
                    DUEL.battleStepState = READ_DIRECT_REPLY;
                    return 0;
                }
                if (Ov002_SlotHasEffect(other, PLAYER_EFFECTS,
                        EARTHBOUND_SPIRITS_INVITATION) != 0) {
                    Ov002_RequestCardPrompt(other, EFFECT_KEY_OPPONENT_CHOICE);
                    DUEL.battleStepState = READ_DIRECT_REPLY;
                    return 0;
                }
            } else {
                BATTLE.direct = 1;
                DUEL.battleStepState = DECLARE_ATTACK;
                return 0;
            }
            if (gOv002_PlayerTypes[player] == COMPUTER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskYesNo(MSG_DIRECT_ATTACK);
            }
            DUEL.battleStepState = READ_DIRECT_CHOICE;
            return 0;
        default:
            DUEL.battleStepState = CHOOSE_MONSTER;
            return 0;
        }
    case READ_DIRECT_CHOICE:
        if (DUEL.dialogResult != 0) {
            BATTLE.direct = 1;
            DUEL.battleStepState = DECLARE_ATTACK;
            return 0;
        }
        DUEL.battleStepState = state + 1;
        /* Fall through. */
    case CHOOSE_MONSTER:
        if (Ov002_CountAttackTargets(player, BATTLE.slot) >= 2) {
            if (Ov002_CountActiveCardsOf(other, PATRICIAN_OF_DARKNESS, -1) != 0) {
                Ov002_QueueShowActiveCardEffects(other, PATRICIAN_OF_DARKNESS);
                Ov002_RequestChooseEffectTarget(other, EFFECT_KEY_OPPONENT_CHOICE, BATTLE.slot);
                DUEL.battleStepState = READ_TARGET_REPLY;
                return 0;
            }
            if (Ov002_CountFaceUpCards(0x1443) != 0) {
                fieldPlayer = Ov002_IsCardActiveAt(1, FIELD_SLOT, 0x1443);
                {
                    Ov002CardWord *fieldSpell =
                            &DUEL.players[fieldPlayer & 1].slots[FIELD_SLOT].card;

                    Ov002_QueueCardActivation(fieldPlayer, FIELD_SLOT, COPY_AT(fieldSpell));
                }
                Ov002_RequestChooseEffectTarget(other, EFFECT_KEY_OPPONENT_CHOICE, BATTLE.slot);
                DUEL.battleStepState = READ_TARGET_REPLY;
                return 0;
            }
            if (Ov002_SlotHasEffect(other, PLAYER_EFFECTS, EARTHBOUND_SPIRITS_INVITATION) != 0) {
                Ov002_RequestChooseEffectTarget(other, EFFECT_KEY_OPPONENT_CHOICE, BATTLE.slot);
                DUEL.battleStepState = READ_TARGET_REPLY;
                return 0;
            }
        }
        if (gOv002_PlayerTypes[player] == COMPUTER) {
            if (BATTLE.replay) {
                canCancel = Ov002_CanDeclineAttackReplay(player, BATTLE.slot);
            } else {
                canCancel = Ov002_CanFinishAttacking(player);
            }
            if (Ov002_AiChooseAttackTarget(player, BATTLE.slot, 1, canCancel == 0) != 0) {
                BATTLE.direct = gOv002_AiState.direct;
                BATTLE.otherSlot = gOv002_AiState.targetSlot;
                DUEL.battleStepState = DECLARE_ATTACK;
                return 0;
            }
            Ov002_CancelAttackSelection(player, BATTLE.slot);
            return 0;
        }
        Ov002_StartScreenCommand(SCREEN_AIM, 0, 0, 0);
        for (slot = 0; slot <= MONSTER_SLOTS - 1; slot++) {
            if (Ov002_CanAttackMonster(player, BATTLE.slot, other, slot, 1) != 0) {
                Ov002_StartScreenCommand(SCREEN_POINT_TO_SLOT, other, slot, 0);
                break;
            }
        }
        if (BATTLE.replay && Ov002_CanDeclineAttackReplay(player, BATTLE.slot) == 0 &&
                Ov002_GetDirectAttackEffectMode(player, BATTLE.slot, 1) != 1) {
            Ov002_StartKind9CardSelection((int)Ov002_FilterAttackTarget);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterAttackTarget);
        }
        DUEL.battleStepState++;
        return 0;

    case READ_MONSTER_CHOICE:
        if (DUEL.selectionDone) {
            if (DUEL.selectedAction == PICK_TARGET) {
                BATTLE.otherSlot = DUEL.selectedArea + DUEL.selectedIndex;
                DUEL.battleStepState = state + 1;
                return 0;
            }
            DUEL.battleStepState = state - 1;
        } else {
            if (BATTLE.replay) {
                DUEL.battleStepState = 0;
                return 0;
            }
            Ov002_CancelAttackSelection(player, BATTLE.slot);
        }
        return 0;

    case DECLARE_ATTACK:
        Ov002_QueueRemoveSlotEffect(other, PLAYER_EFFECTS, EARTHBOUND_SPIRITS_INVITATION, 1);
        if (BATTLE.direct) {
            Ov002_QueueCommand((u16)((player ? SECOND_PLAYER : 0) | DUEL_CMD_ATTACK_DIRECTLY),
                    (u16)BATTLE.slot, 1, 0);
            BATTLE.otherSlot = DIRECT_SLOT;
            cardId = Ov002_GetSlotCardId(player, BATTLE.slot);
            if ((cardId == 0x1a41 || cardId == CYBERDARK_EDGE) && Ov002_CanAttackDirectlyWithoutBlockers(player,
                    BATTLE.slot) == 0 && Ov002_GetDirectAttackEffectMode(player, BATTLE.slot, 1) != 0 &&
                    Ov002_GetDirectAttackEffectMode(player, BATTLE.slot, 0) == 0) {
                Ov002_AddPlayerEffect(player, (u16)Ov002_GetSlotCardId(player, BATTLE.slot), 4, 0);
            }
            return 1;
        }
        Ov002_QueueCommand((u16)((player ? SECOND_PLAYER : 0) | DUEL_CMD_ATTACK_MONSTER),
                (u16)BATTLE.slot, (u16)BATTLE.otherSlot, (u16)BATTLE.other);
        return 1;

    case READ_DIRECT_REPLY:
        if (DUEL.replyValues[0] != 0) {
            BATTLE.direct = 1;
            DUEL.battleStepState = DECLARE_ATTACK;
            return 0;
        }
        Ov002_RequestChooseEffectTarget(other, EFFECT_KEY_OPPONENT_CHOICE, BATTLE.slot);
        DUEL.battleStepState++;
        return 0;

    case READ_TARGET_REPLY:
        BATTLE.otherSlot = (DUEL.replyValues[0] >> 8) & 0xff;
        DUEL.battleStepState = DECLARE_ATTACK;
        return 0;
    }
    return 1;
}
