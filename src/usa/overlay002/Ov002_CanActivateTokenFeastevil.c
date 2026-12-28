#include "../game/ov002_chain.h"
#include "../game/ov002_summon.h"

extern Ov002CardRecord gOv002_DuelCardRecords[];
extern int Card_IsToken(int id);

/* Reply to the Special Summon of a token. */
int Ov002_CanActivateTokenFeastevil(Ov002Effect *effect) {
    if (effect->event != EVENT_SPECIAL_SUMMON) {
        return 0;
    }
    return Card_IsToken(gOv002_DuelCardRecords[((Ov002SummonEvent *)&effect->value)->copy].id);
}
