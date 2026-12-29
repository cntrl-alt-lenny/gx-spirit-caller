#include "game/ov002_areas.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_start_effect.h"
#include "../game/ov002_summon_rules.h"

int Ov002_StartOptionalGraveSummonAndMarkUse(Ov002Effect *self, Ov002Effect *previous) {
    unsigned int packed;
    unsigned char gravePlayer;
    unsigned short graveIndex;
    unsigned short location;
    int result;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
        return -1;
    }
    packed = Ov002_FindCard(self->eventCopy);
    location = packed;
    gravePlayer = packed;
    graveIndex = packed >> 16;
    if (((location >> 8) & 0xff) == GRAVE) {
        if (Card_IsMonster(gOv002_Duel.records[self->eventCopy].id) != 0) {
            if (Ov002_CanSpecialSummonFromGrave(self->player, gravePlayer, graveIndex) != 0) {
                result = Ov002_StartOptionalActivation(self, previous);
                if (result == 1) {
                    Ov002_StartMarkOncePerTurn(self, previous);
                }
                return result;
            }
        }
    }
    return -1;
}
