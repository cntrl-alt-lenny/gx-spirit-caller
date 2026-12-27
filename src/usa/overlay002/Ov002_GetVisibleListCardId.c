#include "../game/ov002_list.h"

extern int func_ov002_021c97ac(int player, int area, int index);

int Ov002_GetVisibleListCardId(int index) {
    int player = LIST_CARDS[index].player;

    if (CARD_LIST.mode == 4 && player == (DUEL_INFO.localPlayer ^ 1)) {
        if (func_ov002_021c97ac(player, REMOVED, index) == 0) {
            return 0;
        }
    }
    if (CARD_LIST.mode == LIST_HIDDEN) {
        return 0;
    }
    return LIST_CARDS[index].id;
}
