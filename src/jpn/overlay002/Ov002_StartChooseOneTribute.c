#include "../game/ov002_effect_steps.h"
#include "../game/ov002_request.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartChooseOneTribute(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_RequestTributeChoice(effect->player, 0xffff, 1);
    }
    return 1;
}
