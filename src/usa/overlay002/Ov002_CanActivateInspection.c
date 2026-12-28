#include "../game/ov002_duel.h"

typedef struct {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
} halfword_bit0_t;

struct Ov002Effect;
int Ov002_CanActivateInspection(struct Ov002Effect *a) {
    if (gOv002_Duel.phase != 1) {
        return 0;
    }
    {
        halfword_bit0_t *hw = (halfword_bit0_t *)((char *)a + 2);
        int bit0 = hw->bit0;
        int row;
        if (gOv002_Duel.turnPlayer == bit0) {
            return 0;
        }
        row = (1 - bit0) & 1;
        return gOv002_Duel.players[row].handCount != 0;
    }
}
