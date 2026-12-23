#include "game/ov002_duel.h"

typedef struct {
    char pad[4];
    int field_4;
} data_022cd73c_t;
extern data_022cd73c_t data_ov002_022cd73c;

typedef struct {
    char pad[0x300];
    int field_300;
} data_022cd968_t;
extern data_022cd968_t data_ov002_022cd968;

void func_ov002_0226ac94(void) {
    data_ov002_022cf16c.requestActive = 1;
    data_ov002_022cf16c.requestState = 0;
    data_ov002_022cf16c.requestRemote = 0;
    if (data_ov002_022cf16c.requestPlayer != (data_ov002_022cd73c.field_4 ^ 1)) {
        return;
    }
    if (data_ov002_022cf16c.linked == 0) {
        return;
    }
    data_ov002_022cd968.field_300 &= ~0x200;
    data_ov002_022cf16c.requestRemote = 2;
}
