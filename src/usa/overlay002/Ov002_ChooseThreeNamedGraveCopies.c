#include "../game/ov002_effect_steps.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);

int Ov002_ChooseThreeNamedGraveCopies(Ov002Effect *effect) {
    int ids[3];
    int i;
    int idx;

    switch (effect->id) {
    case VALKYRION_THE_MAGNA_WARRIOR:
        ids[0] = ALPHA_THE_MAGNET_WARRIOR;
        ids[1] = BETA_THE_MAGNET_WARRIOR;
        ids[2] = GAMMA_THE_MAGNET_WARRIOR;
        break;
    case 0x18a4:
        ids[0] = 0x189e;
        ids[1] = 0x18a0;
        ids[2] = 0x189f;
        break;
    }
    for (i = 0; i < 3; i++) {
        idx = Ov002_FindLastInGraveById(effect->player, ids[i]);
        if (idx >= 0) {
            Ov002CardWord *slots = DUEL.players[effect->player & 1].grave;
            Ov002_AddListTarget(effect, effect->player, GRAVE, slots[idx].index * 2 +
                    slots[idx].player);
        } else {
            return -1;
        }
    }
    return 1;
}
