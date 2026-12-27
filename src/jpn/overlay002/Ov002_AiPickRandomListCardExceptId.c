#include "../game/ov002_list.h"

extern int Ov002_AiIsListCardSelected(int index);
extern unsigned int Ov002_Random(unsigned int upperBound);

int Ov002_AiPickRandomListCardExceptId(u32 excludedId) {
    u32 index;
    u32 count = 0;

    for (index = 0; index < CARD_LIST.count; index++) {
        if (Ov002_AiIsListCardSelected(index) == 0) {
            if (excludedId != LIST_CARDS[index].id) {
                count++;
            }
        }
    }
    if (count == 0) {
        for (index = 0; index < CARD_LIST.count; index++) {
            if (Ov002_AiIsListCardSelected(index) == 0) {
                return index;
            }
        }
    } else {
        u32 pick = Ov002_Random(count);
        for (index = 0; index < CARD_LIST.count; index++) {
            if (Ov002_AiIsListCardSelected(index) == 0) {
                if (excludedId != LIST_CARDS[index].id) {
                    if (pick-- == 0) {
                        return index;
                    }
                }
            }
        }
    }
    return -1;
}
