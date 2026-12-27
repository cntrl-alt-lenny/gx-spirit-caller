#include "../game/ov002_ai.h"

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_AiIsPreviousOpposingLinkTarget(int player, int slotIndex);

int Ov002_AiScoreCard6808Target(int player, int slotIndex) {
    int level = Ov002_GetSlotLevel(player, slotIndex);

    if (Ov002_CountListableCards(player, 0x1a98, level)) {
        if (Ov002_AiIsPreviousOpposingLinkTarget(player, slotIndex)) {
            return 0x64;
        }
        return level;
    }
    return 0;
}
