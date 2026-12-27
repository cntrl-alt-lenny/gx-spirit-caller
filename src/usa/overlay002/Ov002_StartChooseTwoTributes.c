#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);

int Ov002_StartChooseTwoTributes(Ov002Effect *effect) {
    Ov002_RequestTributeChoice(effect->player, 0xffff, 2);
    return 1;
}
