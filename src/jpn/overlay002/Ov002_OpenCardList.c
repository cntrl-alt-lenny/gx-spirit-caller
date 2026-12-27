#include "../game/ov002_list.h"
#include "../game/ov002_prompt.h"

extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern int Ov002_AiChooseListCards(int player, int effectId, int filter, int limit);
extern int Ov002_AiChooseListCardsWithAdjustedLimit(int player, int effectId, int filter,
        int requested);
extern int Ov002_AiChooseDeclaredCardId(int player, int id);
extern void Ov002_ClearDuelBytes(void *dst, int size);

void Ov002_OpenCardList(int player, int mode, int card, int filter) {
    CARD_LIST.player = player;
    CARD_LIST.mode = mode;
    CARD_LIST.chosen = 0;
    Ov002_ClearDuelBytes(LIST_CARDS, 0x200);
    Ov002_ClearDuelBytes(LIST_AREAS, 0x100);
    Ov002_ListCards(player, card, filter);
    if (mode >= LIST_CHOOSE_ONE && PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        if (mode == LIST_CHOOSE_ONE || mode == LIST_HIDDEN) {
            Ov002_AiChooseOneListCard(player, card, filter);
        } else if (mode > LIST_CHOOSE_ONE && mode <= LIST_FIXED_ALL) {
            Ov002_AiChooseListCards(player, card, filter, Ov002_GetListSelectionLimit());
        } else if (mode > LIST_ADJUSTED_BASE && mode <= (LIST_ADJUSTED_ALL + 1)) {
            Ov002_AiChooseListCardsWithAdjustedLimit(
                    player, card, filter, Ov002_GetListSelectionLimit());
        } else if (mode >= LIST_DECLARE) {
            Ov002_AiChooseDeclaredCardId(player, card);
        }
    } else {
        Ov002_StartScreenCommand(SCREEN_CARD_LIST, player, mode, 0);
    }
}
