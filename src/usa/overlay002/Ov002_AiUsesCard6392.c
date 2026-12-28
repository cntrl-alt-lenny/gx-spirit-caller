#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern char gOv002_Duel_SlotCounter[];

int Ov002_AiUsesCard6392(Ov002Effect *effect) {
    int targetCount = Ov002_CountFittingSlotsOf(effect, 1 - effect->player);
    unsigned threshold = *(unsigned *)(gOv002_Duel_SlotCounter + (effect->player & 1) *
            (int)sizeof(Ov002Player) + effect->slot * (int)sizeof(Ov002Slot));
    return (unsigned)targetCount >= threshold;
}
