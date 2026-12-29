#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_battle.h"

int Ov002_ResolveDarknessApproaches(Ov002Effect *self) {
    int location;
    unsigned char targetPlayer;
    int slot;

    if (self->effectNegated != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(self, 0, &location) == 0) {
        goto finishResolution;
    }
    targetPlayer = (unsigned char)location;
    slot = ((unsigned short)location >> 8) & 0xff;
    if (ACTIVE(PLAYER_OFFSET(targetPlayer), slot) != 0) {
        Ov002_FlipCardByEffect(self, targetPlayer, slot, 0);
    }
finishResolution:
    return 0;
}
