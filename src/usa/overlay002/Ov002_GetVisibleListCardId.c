#include "../game/ov002_list.h"

extern int Ov002_IsCardVisible(int player, int area, int index);

int Ov002_GetVisibleListCardId(int index) {
    int player = LIST_CARDS[index].player;

    if (CARD_LIST.mode == 4 && player == (DUEL_INFO.localPlayer ^ 1)) {
        if (Ov002_IsCardVisible(player, REMOVED, index) == 0) {
            return 0;
        }
    }
    if (CARD_LIST.mode == LIST_HIDDEN) {
        return 0;
    }
    return LIST_CARDS[index].id;
}
