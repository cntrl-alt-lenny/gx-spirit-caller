#include "../game/ov002_duel.h"

typedef struct { unsigned short pad; unsigned short side : 1; } Self;

extern int Card_IsMonster(int x);
extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_02292c94(void);
extern int func_ov002_0228d434(int side, int (*predicate)(void), int flag, int mode);
extern int func_ov002_021c37e4(int side, int index);
extern int func_ov002_0227d570(int side, int arg);
int Ov002_AiUsesCostDown(Self *self) {
    int excluded;
    int i;

        if (!((data_ov002_022cf08c.players[self->side & 1].slots[11].flags >> 17) & 1)) {
            excluded = func_ov002_0228d434(self->side, func_ov002_02292c94, 1, 1);
            if (excluded < 0) return 0;
            i = 0;
            if (i < data_ov002_022cf08c.players[self->side & 1].handCount) do {
                int id = data_ov002_022cf08c.players[self->side & 1].hand[i].id;
                if (i != excluded && Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 && Ov002_CountFreeMonsterZones(self->side) != 0) {
                    Ov002CardWord *p = &data_ov002_022cf08c.players[self->side & 1].hand[i];
                    int n = func_ov002_021c37e4(self->side, p->index * 2 + p->player);
                    if (n >= 7) {
                        if (func_ov002_0227d570(self->side, 1) >= 0) return 1;
                    } else if (n >= 5) return 1;
                }
                i++;
            } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
        }
    return 0;
}
