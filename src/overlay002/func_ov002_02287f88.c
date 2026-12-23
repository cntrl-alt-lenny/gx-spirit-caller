#include "game/ov002_duel.h"

typedef struct {
    unsigned short bit0 : 1;
    unsigned short pad : 15;
} hw_t;

extern int func_0202f9e8(int a);
extern int func_ov002_021bd948(int a, int b);
extern int func_ov002_021c8470(int a, int b);

int func_ov002_02287f88(void *a) {
    int i;
    for (i = 0; i <= 4; i++) {
        if (func_0202f9e8(data_ov002_022cf16c.players[((hw_t *)((char *)a + 2))->bit0 & 1].slots[i].card.id) != 0
            && data_ov002_022cf16c.players[((hw_t *)((char *)a + 2))->bit0 & 1].slots[i].active != 0) {
            if (data_ov002_022cf16c.turnPlayer == ((hw_t *)((char *)a + 2))->bit0 && (unsigned)data_ov002_022cf16c.phase <= 2) {
                if (func_ov002_021bd948(((hw_t *)((char *)a + 2))->bit0, i) != 0) {
                    return 1;
                }
            }
            if (func_ov002_021c8470(((hw_t *)((char *)a + 2))->bit0, i) <= 1000) {
                return 1;
            }
        }
    }
    return 0;
}
