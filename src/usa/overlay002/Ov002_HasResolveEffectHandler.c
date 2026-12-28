#include "../game/ov002_chain.h"

int Ov002_HasResolveEffectHandler(Ov002Effect *effect) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);

    return record != 0 && record->resolve != 0;
}
