#include "../game/ov002_list.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiFindUnselectedCardByOwnerAndId(u32 owner, u32 cardId) {
    u32 index;

    for (index = 0; index < CARD_LIST.count; index++) {
        if (Ov002_AiIsListCardSelected(index) == 0 && cardId == LIST_CARDS[index].id &&
                owner == LIST_CARDS[index].player) {
            return index;
        }
    }
    return -1;
}
