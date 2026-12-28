#include "../game/ov002_battle.h"

extern int Ov002_ResolveDestroyTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveDestroyTargetIfActive(Ov002Effect *effect, Ov002Effect *previous) {
    char *row = (char *)&DUEL + PLAYER_OFFSET(effect->player) + 0x30;
    Ov002CardWord *card = (Ov002CardWord *)(row + SLOT_OFFSET(effect->slot));

    if (effect->copy != COPY_AT(card)) {
        return 0;
    }
    if (ACTIVE(PLAYER_OFFSET(effect->player), effect->slot) == 0) {
        return 0;
    }
    return Ov002_ResolveDestroyTarget(effect, previous);
}

