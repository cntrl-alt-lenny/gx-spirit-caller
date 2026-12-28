#include "../game/ov002_effect.h"

typedef struct {
    u16 id;
    u8 pad[22];
} Entry;

typedef struct {
    u8 pad0[0x300];
    Entry e[16];
    int pad1;
    int count;
} Data;

extern Data gOv002_Chain;

int Ov002_CanActivateWithDistinctChainIds(Ov002Effect *effect, Ov002Effect *b)
{
    int i, j;
    if (b == 0) {
        return 0;
    }
    for (i = gOv002_Chain.count - 1; i >= 0; i--) {
        u16 v = gOv002_Chain.e[i].id;
        for (j = i - 1; j >= 0; j--) {
            if (v == gOv002_Chain.e[j].id) {
                return 0;
            }
        }
    }
    return 1;
}
