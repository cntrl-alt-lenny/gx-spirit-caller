#include "../game/ov002_summon.h"

extern u32 Card_GetType(int id);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot);

int Ov002_CanActivateTriage(Ov002Effect *effect, Ov002Effect *previous) {
    u32 type;

    if (previous != 0) {
        return 0;
    }
    switch (effect->event) {
    case RESPOND_NORMAL_SUMMON:
    case RESPOND_FLIP_SUMMON:
    case RESPOND_SPECIAL_SUMMON:
        if (SLOT(effect->eventPlayer, effect->eventSlot).card.id != 0) {
            type = Card_GetType(DUEL.records[effect->eventCopy].id);
            if (Ov002_CountFaceUpMonstersOfTypeExcept(0, type,
                    effect->eventPlayer == 0 ? effect->eventSlot : -1) != 0) {
                return 1;
            }
            if (Ov002_CountFaceUpMonstersOfTypeExcept(1, type,
                    effect->eventPlayer == 1 ? effect->eventSlot : -1) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
