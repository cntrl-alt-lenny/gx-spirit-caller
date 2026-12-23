#include "game/ov002_duel.h"

typedef struct {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
} halfword_bit0_t;

int func_ov002_02202154(void *a) {
    if (data_ov002_022cf16c.phase != 1) {
        return 0;
    }
    {
        halfword_bit0_t *hw = (halfword_bit0_t *)((char *)a + 2);
        int bit0 = hw->bit0;
        int row;
        if (data_ov002_022cf16c.turnPlayer == bit0) {
            return 0;
        }
        row = (1 - bit0) & 1;
        return data_ov002_022cf16c.players[row].handCount != 0;
    }
}
