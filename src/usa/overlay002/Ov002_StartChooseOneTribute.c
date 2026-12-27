#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);

int Ov002_StartChooseOneTribute(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_RequestTributeChoice(effect->player, 0xffff, 1);
    }
    return 1;
}
