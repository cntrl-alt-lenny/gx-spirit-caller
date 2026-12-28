#include "game/ov002_areas.h"
#include "game/ov002_chain.h"

extern int data_ov002_022d016c[];
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void func_ov002_021d93e0(int a, int b, int c);

int Ov002_ResolveEternalDread(Ov002Effect *effect) {
    int player;
    int i;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022d016c[0xcec / 4] ^ i;
        if (Ov002_EffectStillFitsSlot(effect, player, FIELD_SLOT)) {
            func_ov002_021d93e0(player, 10, 2);
        }
    }
    return 0;
}

