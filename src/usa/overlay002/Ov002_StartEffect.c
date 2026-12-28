#include "../game/ov002_chain.h"

int Ov002_StartEffect(void *effect, int previous) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);
    Ov002EffectHandler handler;

    if (record == 0 || (handler = record->start) == 0) {
        return 1;
    }
    return handler(effect, (Ov002Effect *)previous);
}
