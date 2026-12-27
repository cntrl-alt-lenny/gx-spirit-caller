#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern unsigned short data_ov002_022cf0c2[];

int Ov002_CanActivateAgainstFaceUpDefender(void) {
    int player, slot;
    unsigned short faceUp, battlePosition;

    if (BATTLE.direct != 0) {
        return 0;
    }
    player = BATTLE.other & 1;
    slot = BATTLE.otherSlot;
    faceUp = *(unsigned short *)((char *)data_ov002_022cf0c4 + player * (int)sizeof(Ov002Player) +
            slot *
            (int)sizeof(Ov002Slot));

    if (faceUp == 0) {
        return 0;
    }
    battlePosition = *(unsigned short *)((char *)data_ov002_022cf0c2 + player *
            (int)sizeof(Ov002Player) + slot *
            (int)sizeof(Ov002Slot));
    return battlePosition != 0;
}
