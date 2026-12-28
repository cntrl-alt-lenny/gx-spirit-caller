#include "../game/ov002_chain.h"

int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);
    Ov002EffectHandler handler;

    if (record == 0 || (handler = record->canActivate) == 0) {
        return 1;
    }
    return handler(effect, context);
}
