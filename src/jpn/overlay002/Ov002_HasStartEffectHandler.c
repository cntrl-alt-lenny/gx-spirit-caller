#include "../game/ov002_chain.h"

int Ov002_HasStartEffectHandler(void *effect) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);

    return record != 0 && record->start != 0;
}
