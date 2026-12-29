#include "../game/ov002_effect_steps.h"
#include "../game/ov002_request.h"

int Ov002_StartChooseTwoTributes(Ov002Effect *effect) {
    Ov002_RequestTributeChoice(effect->player, 0xffff, 2);
    return 1;
}
