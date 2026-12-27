#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);

int Ov002_AiUsesInsectBarrier(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov002_CountFaceUpMonstersOfType(1 - effect->player, 0xa) > 0) {
            return 1;
        }
    }
    return 0;
}
