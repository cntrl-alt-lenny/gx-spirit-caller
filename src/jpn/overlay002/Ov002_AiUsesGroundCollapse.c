#include "../game/ov002_ai.h"

extern int Ov002_CountFreeMonsterZones(unsigned int);

int Ov002_AiUsesGroundCollapse(Ov002Effect *effect) {
    return Ov002_CountFreeMonsterZones(1 - effect->player) >= 2;
}
