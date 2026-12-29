#include "game/card_ids.h"
#include "../game/ov002_chain_state.h"
#include "ov002_core.h"

int Ov002_GetOwnListableHandAction(int a, int b, int c)
{
    Ov002Effect *p = gOv002_Chain.effect;
    if (a == (p->player ^ p->swapPlayer) && b == 11) {
        int v = p->id;
        if (v == SERIAL_SPELL) {
            v = ((u16 *)p)[-12];
        }
        if (Ov002_CountListableCards(a, v, c) != 0) {
            return 0x800;
        }
    }
    return 0;
}
