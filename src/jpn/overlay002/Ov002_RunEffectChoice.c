#include "../game/ov002_chain.h"

int Ov002_RunEffectChoice(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);
    Ov002EffectHandler handler;

    if (record == 0 || (handler = record->choose) == 0) {
        return 1;
    }
    return handler(effect, previous);
}
