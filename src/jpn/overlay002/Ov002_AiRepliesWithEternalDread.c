#include "../game/ov002_ai.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int func_ov002_021b9d68(int player, int slot);

int Ov002_AiRepliesWithEternalDread(Ov002Effect *effect) {
    if (Ov002_IsCardActiveAt(effect->player, FIELD_SLOT, CLOCK_TOWER_PRISON)) {
        return func_ov002_021b9d68(effect->player, FIELD_SLOT) < 4;
    }
    return 0;
}
