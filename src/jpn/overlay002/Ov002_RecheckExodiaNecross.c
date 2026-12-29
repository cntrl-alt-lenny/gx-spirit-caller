#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_recheck.h"

s32 Ov002_RecheckExodiaNecross(void) {
    s32 player, slot, pass;
    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, EXODIA_NECROSS) != 0) {
                if (Ov002_CountInGrave(player, RIGHT_LEG_OF_THE_FORBIDDEN_ONE) == 0 ||
                        Ov002_CountInGrave(player, LEFT_LEG_OF_THE_FORBIDDEN_ONE) == 0 ||
                        Ov002_CountInGrave(player, RIGHT_ARM_OF_THE_FORBIDDEN_ONE) == 0 ||
                        Ov002_CountInGrave(player, LEFT_ARM_OF_THE_FORBIDDEN_ONE) == 0 ||
                        Ov002_CountInGrave(player, EXODIA_THE_FORBIDDEN_ONE) == 0) {
                    Ov002_DestroySlotByCardId(player, slot, 0, 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}
