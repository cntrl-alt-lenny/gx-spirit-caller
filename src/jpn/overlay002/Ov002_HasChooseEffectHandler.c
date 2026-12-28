#include "../game/ov002_chain.h"

int Ov002_HasChooseEffectHandler(Ov002Effect *effect) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);

    return record != 0 && record->choose != 0;
}
