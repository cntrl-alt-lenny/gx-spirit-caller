#include "game/ov002_prompt.h"
#include "game/ov002_battle.h"
#include "game/card_ids.h"
#include "game/ov002_attack.h"
#include "game/ov002_choose_targets.h"
#include "game/ov002_display_commands.h"
#include "game/ov002_field_counts.h"
#include "game/ov002_field_selection.h"
#include "game/ov002_prediction.h"
#include "game/ov002_queue.h"
#include "game/ov002_request.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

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

/* Chooses the target, or a direct attack, one step of DUEL.battleStepState per call; 1 when the
 * attack is declared. 0: after a change on the field, ask whether to go on. 1: cases without a
 * choice, then whether to attack directly. CHOOSE_MONSTER and READ_MONSTER_CHOICE: the target.
 * Some effects give both choices to the opponent; the two READ_..._REPLY steps read the answers. */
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
            Ov002_QueueAddPlayerEffect(player, LAST_TURN, 4, 0);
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
                Ov002_QueueAddPlayerEffect(player, (u16)Ov002_GetSlotCardId(player, BATTLE.slot), 4, 0);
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
