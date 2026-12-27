#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int func_ov002_021ede3c(Ov002Effect *effect, int player, int targetSlot) {
    int playerOffset = (player & 1) * (int)sizeof(Ov002Player);
    char *row = ((char *)&DUEL) + playerOffset + 0x30;
    Ov002CardWord *slot = (Ov002CardWord *)(targetSlot * (int)sizeof(Ov002Slot) + row);
    unsigned int id = slot->id;

    if (targetSlot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(effect, player, targetSlot) != 0) {
        return 0;
    }
    return (*(unsigned int *)(data_ov002_022cf0cc + playerOffset + targetSlot *
            (int)sizeof(Ov002Slot)) >>
            4) & 1;
}
