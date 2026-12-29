#include "../game/ov002_list.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiFindUnselectedCardById(int cardId) {
    unsigned index;

    for (index = 0; index < CARD_LIST.count; index++) {
        if (Ov002_AiIsListCardSelected(index) == 0) {
            if (cardId == (int)LIST_CARDS[index].id) {
                return index;
            }
        }
    }
    return -1;
}
