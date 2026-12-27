#include "../game/ov002_list.h"

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_RunAreaAction(int player, int area, int cardId, int copy);

void Ov002_ChooseAreaAction(int unused, int player, int area) {
    Ov002CardWord *idEntry, *playerEntry, *indexEntry;

    switch (DUEL.actionState) {
    case 0:
        Ov002_ShowPrompt(player, 0x114);
        DUEL.actionState++;
        break;
    case 1:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, 0xfffe, area);
        DUEL.actionState++;
        break;
    case 2:
        /* The original reads the selection separately for all three fields. */
        idEntry = Ov002_GetChosenListCard();
        playerEntry = Ov002_GetChosenListCard();
        indexEntry = Ov002_GetChosenListCard();
        Ov002_RunAreaAction(player, area, idEntry->id, indexEntry->index * 2 + playerEntry->player);
        DUEL.selectionDone = 0;
        break;
    }
}
