#include "../game/ov002_duel.h"

typedef struct {
    char pad[0x18];
    int field_18;
} data_022cd3f4_t;
extern data_022cd3f4_t gOv002_Battle;

extern void Ov002_QueueCommand(unsigned short x, unsigned short y,
                               unsigned short one1, unsigned short one2);

void Ov002_CancelAttackSelection(int a, int b) {
    data_ov002_022cf08c.battleStep = 1;
    data_ov002_022cf08c.battleStepState = 0;
    if (gOv002_Battle.field_18 == 0) {
        return;
    }
    {
        int flag = (a != 0) ? 0x8000 : 0;
        unsigned short x = (unsigned short)(flag | 0x1b);
        unsigned short y = (unsigned short)b;
        Ov002_QueueCommand(x, y, 1, 1);
    }
}
