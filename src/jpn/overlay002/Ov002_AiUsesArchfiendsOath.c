#include "../game/ov002_ai.h"

extern int data_ov002_022cf09c[];
extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesArchfiendsOath(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 0) {
        return Ov002_AiAcceptsFieldDuplicate(effect, previous);
    }
    return *(unsigned int *)((char *)data_ov002_022cf09c + (effect->player & 1) *
            (int)sizeof(Ov002Player)) < 0x14;
}
