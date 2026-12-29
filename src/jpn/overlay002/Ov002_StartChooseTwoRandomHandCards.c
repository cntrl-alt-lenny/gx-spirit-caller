#include "../game/ov002_effect.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_request.h"

int Ov002_StartChooseTwoRandomHandCards(Ov002Effect *p) {
    if (Ov002_CountHandExceptSource(p, p->player) >= 2) {
        Ov002_RequestRandomHandIndexOrRemoval(p->player, 2);
        p->targets[2] = 1;
    }
    return 1;
}
