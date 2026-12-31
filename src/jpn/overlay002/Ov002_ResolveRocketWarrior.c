#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter, unsigned short value);

/* The opposing monster must still be the face-up copy that battled. */
int Ov002_ResolveRocketWarrior(Ov002Effect *effect) {
    int other = BATTLE.other;
    int player = BATTLE.player;
    int slot = BATTLE.otherSlot;

    if (BATTLE.sides[1 - player].packed == COPY(SLOT(other, slot).card)) {
        if (SLOT(other, slot).faceUp != 0) {
            Ov002_QueueAddSlotEffect(other, slot, effect->id, 2, 0);
        }
    }
    return 0;
}
