#include "../game/ov002_ai.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiRepliesWithThunderOfRuler(Ov002Effect *effect) {
    if (Ov002_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, effect->id) != 0) {
        return 0;
    }
    return Ov002_AiCompareBoards(effect->player) < 0;
}
