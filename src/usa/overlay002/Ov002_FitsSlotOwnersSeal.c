#include "ov002_core.h"
#include "../game/ov002_effect.h"

struct Ov002LevelWord {
    unsigned int id : 13;
    unsigned int half : 1;
    unsigned int : 8;
    unsigned int level : 8;
    unsigned int : 2;
};

extern int Ov002_CanChangeControl(int self, int idx, int id);

int Ov002_FitsSlotOwnersSeal(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    char *rowptr = gOv002_Duel + (player & 1) * 0x868;
    struct Ov002LevelWord *w = (struct Ov002LevelWord *)((rowptr + 0x30) + idx * 0x14);
    if (w->id == 0) {
        return 0;
    }
    if (player == w->half) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, idx, effect->id) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, idx) == 0;
}
