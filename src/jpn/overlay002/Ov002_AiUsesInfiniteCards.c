#include "../game/ov002_ai.h"

extern char data_ov002_022cf098[];
extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesInfiniteCards(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (*(unsigned int *)(data_ov002_022cf098 + (effect->player & 1) *
                (int)sizeof(Ov002Player)) > 5) {
            return 1;
        }
    }
    return 0;
}
