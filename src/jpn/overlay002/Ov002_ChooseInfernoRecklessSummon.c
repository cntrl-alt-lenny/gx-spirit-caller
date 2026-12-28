/* Ov002_ChooseInfernoRecklessSummon: family 8 sibling (same helper as 022431a8). */
#include "../game/ov002_effect.h"

/* Ov002Effect.value as the details of an event. */
typedef struct {
    unsigned int low9 : 9;
    unsigned int bit9 : 1;
    unsigned int tag4 : 4;
    unsigned int rest : 18;
} EventValue;

extern void Ov002_StoreFieldTargetCopy(Ov002Effect *effect, unsigned int side, unsigned int slot);

int Ov002_ChooseInfernoRecklessSummon(Ov002Effect *effect) {
    EventValue *event = (EventValue *)&effect->value;

    Ov002_StoreFieldTargetCopy(effect, event->bit9, event->tag4);
    return 1;
}
