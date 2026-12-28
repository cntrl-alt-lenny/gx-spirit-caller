#include "../game/ov002_effect.h"
#include "game/card_ids.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateRecoverFusionMaterial(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_FindLastInGraveById(effect->player, POLYMERIZATION) < 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, previous);
}
