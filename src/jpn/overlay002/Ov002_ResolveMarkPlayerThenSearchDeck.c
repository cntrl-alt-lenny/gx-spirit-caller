#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_ResolveAddDeckChoiceToHand(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveMarkPlayerThenSearchDeck(Ov002Effect *effect, Ov002Effect *previous) {
    int side = effect->player;
    int idx = effect->slot;
    int key = effect->copy;
    Ov002CardWord *row = &SLOT(side, idx).card;

    if (key != COPY_AT(row)) {
        return 0;
    }
    if (SLOT(side, idx).faceUp == 0) {
        return 0;
    }
    if (EFFECTS.resolveResult == 0x80) {
        if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, 0x14c4) != 0) {
            return 0;
        }
        Ov002_AddPlayerEffect(effect->player, 0x14c4, 1, 0);
    }
    return Ov002_ResolveAddDeckChoiceToHand(effect, previous);
}
