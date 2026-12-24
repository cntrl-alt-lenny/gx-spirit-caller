#include "game/ov002_duel.h"

typedef struct { unsigned short side : 1; unsigned short slot : 5; unsigned short rest : 10; } Flags;
typedef struct {
    unsigned short id;
    Flags flags;
    unsigned short pad[4];
    unsigned short kind;
} Header;

extern int func_ov002_021c1ef0(void *a0, int a1, int a2);
extern int func_ov002_021b33b0(int a1, int a2, int player, int slot);
extern int func_ov002_021b3ac0(int a1, int a2, int player, int slot);
extern int func_ov002_021ef41c(int unused0, int a1, int a2);
int Ov002_FitsSlotCyberRaider(Header *a0, int a1, int a2) {
    int player;
    int slot;
    Ov002Slot *p;
    if (a2 < 5 || a2 >= 10) return 0;
    if (data_ov002_022cf16c.players[a1 & 1].slots[a2].card.id == 0) return 0;
    if (func_ov002_021c1ef0(a0, a1, a2) == 0) return 0;
    if (a0->kind == 2) {
        for (player = 0; player < 2; player++) {
            p = data_ov002_022cf16c.players[player & 1].slots;
            for (slot = 0; slot <= 4; slot++, p++) {
                if (p->card.id != 0) {
                    if (func_ov002_021b33b0(a1, a2, player, slot) != 0) {

                        if (player == a0->flags.side && (int)a0->flags.slot == slot) {
                        } else
                        {
                            if (func_ov002_021b3ac0(a1, a2, a0->flags.side, ((Header *)a0)->flags.slot) != 0) return 1;
                        }
                        return 0;
                    }
                }
            }
        }
    } else {
        return func_ov002_021ef41c((int)a0, a1, a2);
    }
    return 0;
}
