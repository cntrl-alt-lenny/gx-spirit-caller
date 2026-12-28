#include "../game/ov002_effect_steps.h"

struct Ov002Self;

extern int Ov002_AskYesNo(int text);
extern void Ov002_SelectListCardByOrder(int order);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags);
extern int Ov002_IsOwnOccupiedMonsterSlot(struct Ov002Self *self, int player, int idx);
extern int Ov002_CanActivateRemoveMonstersByLevel(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiChooseListCards(int player, int effectId, int filter, int limit);

/* targets[0] holds whether to remove monsters, targets[1] how many. */
int Ov002_StartSkullLair(Ov002Effect *effect, Ov002Effect *previous) {
    int limit, n;
    int low, high;
    int p, s, found;
    u32 id;

    switch (EFFECTS.startState) {
    case 0:
        if (effect->category == 3) {
            DUEL.dialogResult = 1;
        } else if (Ov002_CanActivateRemoveMonstersByLevel(effect, previous) == 2) {
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskYesNo(0x10e);
            }
        } else {
            DUEL.dialogResult = 0;
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        effect->targets[0] = DUEL.dialogResult;
        if (DUEL.dialogResult == 0) {
            return 1;
        }
        EFFECTS.startState++;
        return 0;
    }
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, 0x14a0) == 0) {
        switch (EFFECTS.startState) {
        case 2:
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                if (Ov002_CountMonstersInGrave(effect->player) > 12) {
                    n = 12;
                } else {
                    n = Ov002_CountMonstersInGrave(effect->player);
                }
                for (limit = n; limit > 0; limit--) {
                    effect->targets[1] = limit;
                    if (Ov002_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                        break;
                    }
                }
                if (limit == 0) {
                    for (limit = 1; limit <= n; limit++) {
                        effect->targets[1] = limit;
                        if (Ov002_CountFittingSlotsOf(effect, effect->player) != 0) {
                            break;
                        }
                    }
                }
                Ov002_AiChooseListCards(effect->player, effect->id, 0, limit);
                EFFECTS.startState = 5;
                EFFECTS.handlerState = 0;
                return 0;
            }
            Ov002_ShowPrompt(effect->player, 0xa4);
            EFFECTS.startState++;
            return 0;
        case 3:
            Ov002_OpenCardList(effect->player, 0x33, effect->id, 0);
            EFFECTS.startState++;
            return 0;
        case 4:
            effect->targets[1] = DUEL.dialogResult;
            if (Ov002_CountFittingSlots(effect) == 0) {
                EFFECTS.startState--;
                return 0;
            }
            EFFECTS.startState++;
            EFFECTS.handlerState = 0;
            return 0;
        case 5:
            if ((u32)EFFECTS.handlerState < DUEL.dialogResult) {
                Ov002_SelectListCardByOrder(EFFECTS.handlerState + 1);
                Ov002_QueueRemoveFromPlayByGraveCopy(effect->player, Ov002_GetChosenListCard(),
                        0);
                EFFECTS.handlerState++;
                return 0;
            }
            break;
        }
    } else {
        switch (EFFECTS.startState) {
        case 2:
            Ov002_ShowPrompt(effect->player, 0xa4);
            EFFECTS.startState++;
            EFFECTS.handlerState = 0;
            return 0;
        case 3:
            if (Ov002_CountMonsters(effect->player) == 0) {
                EFFECTS.startState = 5;
                return 0;
            }
            low = EFFECTS.handlerState;
            high = low + Ov002_CountMonsters(effect->player);
            found = 0;
            for (p = 0; p < 2; p++) {
                Ov002Slot *slot = DUEL.players[p & 1].slots;
                for (s = 0; s < 5; s++, slot++) {
                    id = slot->card.id;
                    int value = Ov002_GetSlotLevel(p, s);
                    if (id != 0 && value > low && value <= high) {
                        found = 1;
                        break;
                    }
                }
            }
            if (found == 0) {
                EFFECTS.startState = 5;
                return 0;
            }
            Ov002_StartSlotSelection(effect->player, effect->id,
                    (int)Ov002_IsOwnOccupiedMonsterSlot);
            EFFECTS.startState++;
            return 0;
        case 4:
            if (Ov002_IsTargetPicked() != 0) {
                Ov002_RemoveSlotFromPlay(effect, DUEL.selectedPlayer,
                        DUEL.selectedArea + DUEL.selectedIndex, 0);
                EFFECTS.handlerState++;
                EFFECTS.startState--;
            } else {
                if (EFFECTS.handlerState == 0) {
                    EFFECTS.startState = 0;
                } else {
                    effect->targets[1] = EFFECTS.handlerState;
                    if (Ov002_CountFittingSlots(effect) != 0) {
                        EFFECTS.startState++;
                    }
                }
            }
            return 0;
        case 5:
            effect->targets[1] = EFFECTS.handlerState;
            EFFECTS.startState++;
            return 0;
        }
    }
    return 1;
}
