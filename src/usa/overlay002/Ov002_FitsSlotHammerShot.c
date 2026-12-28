#include "../game/ov002_chain.h"

extern int Ov002_GetSlotAttack(int player, int slot);

/* Fits face-up monsters in Attack Position. Once Ov002_ResolveDestroyByExtremeStat has stored the
 * highest ATK in targets[0] and set statStored, only monsters with that ATK fit. */
int Ov002_FitsSlotHammerShot(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (SLOT(player, slot).battlePosition != 0) {
        return 0;
    }
    if (effect->statStored != 0) {
        return effect->targets[0] == Ov002_GetSlotAttack(player, slot);
    }
    return 1;
}
