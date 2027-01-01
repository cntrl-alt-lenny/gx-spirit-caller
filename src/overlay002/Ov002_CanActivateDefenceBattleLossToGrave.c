#include "game/ov002_card_copies.h"
#include "game/ov002_effect_steps.h"
#include "game/ov002_battle.h"
#include "game/card_text.h"

int Ov002_CanActivateDefenceBattleLossToGrave(Ov002Effect *effect) {
    int eventValue;
    unsigned recordOffset;
    Ov002CardRecord *e;
    if (effect->event == EVENT_DESTROYED) {
        eventValue = effect->value;
        if (((unsigned)(eventValue << 17) >> 31) == 0) {
            return 0;
        }
        if (((unsigned)(eventValue << 9) >> 28) != 0xe) {
            return 0;
        }
        recordOffset = (unsigned)(eventValue << 23) >> 21;
        e = (Ov002CardRecord *)((char *)gOv002_DuelCardRecords + recordOffset);
        return Card_IsMonster((int)e->id) != 0 ? 1 : 0;
    }
    return 0;
}
