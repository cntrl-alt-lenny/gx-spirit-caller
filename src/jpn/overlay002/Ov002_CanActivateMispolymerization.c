#include "../game/ov002_chain.h"
#include "../game/ov002_summon.h"

extern Ov002CardRecord gOv002_DuelCardRecords[];
extern int Card_IsFusion(int id);

/* Reply to the Special Summon of a Fusion Monster. */
int Ov002_CanActivateMispolymerization(Ov002Effect *effect) {
    if (effect->event != EVENT_SPECIAL_SUMMON) {
        return 0;
    }
    return Card_IsFusion(gOv002_DuelCardRecords[((Ov002SummonEvent *)&effect->value)->copy].id);
}
