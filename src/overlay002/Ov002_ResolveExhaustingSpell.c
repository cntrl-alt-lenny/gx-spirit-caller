#include "game/ov002_duel.h"

extern int func_ov002_021b9e00(int arg0, int arg1);
extern void func_ov002_021d91e0(int a, int b, int c);

int Ov002_ResolveExhaustingSpell(void) {
    int player;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf16c.turnPlayer ^ i;
        for (j = 0; j <= 10; j++) {
            if (data_ov002_022cf16c.players[player & 1].slots[j].active) {
                int v = func_ov002_021b9e00(player, j);
                if (v)
                    func_ov002_021d91e0(player, j, -v);
            }
        }
    }
    return 0;
}
