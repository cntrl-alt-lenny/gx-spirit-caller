#include "../game/ov002_duel.h"

typedef struct {
    unsigned short bit0 : 1;
    unsigned short pad : 15;
} hw_t;

extern int Card_GetFlipKind(int a);
extern int Ov002_CanChangeBattlePosition(int a, int b);
extern int Ov002_GetSlotAttack(int a, int b);

int func_ov002_02287e78(void *a) {
    int i;
    for (i = 0; i <= 4; i++) {
        if (Card_GetFlipKind(data_ov002_022cf08c.players[((hw_t *)((char *)a + 2))->bit0 & 1].slots[i].card.id) != 0
            && data_ov002_022cf08c.players[((hw_t *)((char *)a + 2))->bit0 & 1].slots[i].active != 0) {
            if (data_ov002_022cf08c.turnPlayer == ((hw_t *)((char *)a + 2))->bit0 && (unsigned)data_ov002_022cf08c.phase <= 2) {
                if (Ov002_CanChangeBattlePosition(((hw_t *)((char *)a + 2))->bit0, i) != 0) {
                    return 1;
                }
            }
            if (Ov002_GetSlotAttack(((hw_t *)((char *)a + 2))->bit0, i) <= 1000) {
                return 1;
            }
        }
    }
    return 0;
}
