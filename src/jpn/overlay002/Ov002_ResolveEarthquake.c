#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

/* Try each fitting monster, starting with the turn player. Immunity can block the move. */
int Ov002_ResolveEarthquake(Ov002Effect *effect) {
    int player;
    int slot;
    int i;

    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov002_TryChangePosition(effect, player, slot, 0, 1);
            }
        }
    }
    return 0;
}
