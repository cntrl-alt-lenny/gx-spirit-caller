/* Ov002_ChooseDefendingSlot: sibling of 022446ec (different helper). */
#include "../game/ov002_effect.h"

struct F02244fc4Pool {
    int f0;
    int f4;
    char pad[0x18];
    int f20;
};

extern struct F02244fc4Pool gOv002_Battle;

int Ov002_ChooseDefendingSlot(Ov002Effect *arg) {
    Ov002_AddTarget(arg, gOv002_Battle.f4, gOv002_Battle.f20);
    return 1;
}
