#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);
extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesCathedralOfNobles(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category != 0) {
        if (Ov002_CountSpellsAndTrapsWithFilters(1 - effect->player, 1, 0, 0) != 0) {
            return 0;
        }
        return Ov002_CountMonsters(1 - effect->player) == 0;
    }
    return Ov002_AiAcceptsFieldDuplicate(effect, previous);
}
