#include "../game/ov002_duel.h"

typedef struct { unsigned short flags, value; char pad[0x808]; int active, state; } Event;
extern Event data_ov002_022ce870;
extern int data_ov002_022cd65c[];

extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
extern void func_ov002_021b0a74(int id, int value);
extern void func_ov002_021b0afc(void *self, int arg);
void Ov002_CommandSetLifePoints(void) {
    int flag = (data_ov002_022ce870.flags & 0x8000) != 0;
    int value = data_ov002_022ce870.value;
    int old;
    switch (data_ov002_022ce870.state) {
    case 0:
        func_ov002_0229acd0(13, flag, value, 0);
        ++data_ov002_022ce870.state;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(13) != 0) return;
        old = data_ov002_022cf08c.players[flag & 1].lifePoints;
        data_ov002_022cf08c.players[flag & 1].lifePoints = value;
        if (flag == data_ov002_022cd65c[1] && data_ov002_022cf08c.players[flag & 1].lifePoints < old)
            func_ov002_021b0a74(54, 1);
        func_ov002_021b0afc((void *)19, data_ov002_022cf08c.players[data_ov002_022cd65c[1] & 1].lifePoints);
        func_ov002_021b0afc((void *)20, data_ov002_022cf08c.players[(data_ov002_022cd65c[1] ^ 1) & 1].lifePoints - data_ov002_022cf08c.players[data_ov002_022cd65c[1] & 1].lifePoints);
        data_ov002_022ce870.active = 0;
        break;
    }
}
