#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon.h"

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
extern void Ov002_ActivateSelectedFieldCard(Ov002Effect *previous);
extern void Ov002_ActivateSelectedHandMonster(Ov002Effect *previous);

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
