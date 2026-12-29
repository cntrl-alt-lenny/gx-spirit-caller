#include "../game/ov002_chain.h"

int Ov002_HasStartEffectHandler(Ov002Effect *effect) {
    const CardEffect *record = Ov002_FindEffectRecord(effect);

    return record != 0 && record->start != 0;
}
