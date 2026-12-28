#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

enum {
    ACTION_LIST = 1,
    ACTION_SPECIAL_SUMMON,
    ACTION_NORMAL_SUMMON = 4,
    ACTION_FLIP_SUMMON,
    ACTION_SET_MONSTER,
    ACTION_SET_BACK_ROW,
    ACTION_POSITION_8,
    ACTION_POSITION_9,
    ACTION_SURRENDER
};
extern int Card_IsMonster(int id);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern void Ov002_ActivateSelectedFieldCard(int previous);
extern void Ov002_ActivateSelectedHandMonster(int previous);
extern void Ov002_StartSelectedFlipSummon(void);
extern void Ov002_PlaceSelectedSpellOrTrap(int activate, int reply, void *previous);
extern void Ov002_ChangeSelectedBattlePosition(int action);
extern void Ov002_ChooseAreaAction(int unused, int player, int area);
extern void Ov002_ConfirmSurrender(void);
extern int Ov002_StartSelectedSummon(int normalOrSet, int special, int options);

void Ov002_DispatchSelectedAction(void) {
    int action = TURN.selectedAction;

    switch (action) {
    case ACTION_POSITION_8:
    case ACTION_POSITION_9:
        Ov002_ChangeSelectedBattlePosition((u16)action);
        return;
    case ACTION_FLIP_SUMMON:
        Ov002_StartSelectedFlipSummon();
        return;
    case ACTION_SET_MONSTER:
        Ov002_StartSelectedSummon(0, 0, 1);
        return;
    case ACTION_SET_BACK_ROW:
        Ov002_PlaceSelectedSpellOrTrap(0, 0, 0);
        return;
    case ACTION_NORMAL_SUMMON:
        Ov002_StartSelectedSummon(1, 0, 1);
        return;
    case ACTION_SPECIAL_SUMMON:
        Ov002_StartSelectedSummon(1, 1, 0);
        return;
    case ACTION_ACTIVATE: {
        int area = TURN.selectedArea;
        switch (area) {
        case HAND:
            if (Card_IsMonster(TURN.selectedId)) {
                Ov002_ActivateSelectedHandMonster(0);
                return;
            }
            Ov002_PlaceSelectedSpellOrTrap(1, 0, 0);
            return;
        case EXTRA_DECK:
        case DECK:
        case GRAVE:
        case REMOVED:
            Ov002_ChooseAreaAction(0, TURN.selectedPlayer, area);
            return;
        default:
            Ov002_ActivateSelectedFieldCard(0);
            return;
        }
    }
    case ACTION_SURRENDER:
        Ov002_ConfirmSurrender();
        return;
    case ACTION_LIST:
        Ov002_OpenCardList(TURN.selectedPlayer, TURN.selectedArea - HAND, -1, TURN.selectedArea);
        TURN.selectionDone = 0;
        return;
    default:
        TURN.selectionDone = 0;
        return;
    }
}
