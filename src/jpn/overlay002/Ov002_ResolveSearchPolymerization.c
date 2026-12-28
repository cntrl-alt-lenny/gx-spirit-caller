#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInDeckById(int player, int id);
extern int Ov002_AddDeckCardToHand(int, void *);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowOtherDeck(int player);

int Ov002_ResolveSearchPolymerization(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80: {
        int idx = Ov002_FindInDeckById(effect->player, POLYMERIZATION);
        if (idx >= 0) {
            if (Ov002_AddDeckCardToHand(effect->player, ((char *)&DUEL) + (effect->player & 1) *
                    0x868 + 0x260 + idx * 4)) {
                return 0x64;
            }
        }
        Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
        return 0x6f;
    }
    case 0x6f:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
