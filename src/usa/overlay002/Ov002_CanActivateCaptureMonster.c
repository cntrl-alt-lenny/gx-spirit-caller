#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateCaptureMonster(Ov002Effect *effect, Ov002Effect *context) {
    int player = effect->player;
    int slot = effect->slot;

    if (Ov002_GetCaptureSource(player, slot) != 0xffff) {
        return 0;
    }
    if (Ov002_FindFreeSpellZone(player) == -1) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(effect, context);
}
