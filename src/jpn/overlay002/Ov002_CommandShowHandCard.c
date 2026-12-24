#include "../game/ov002_duel.h"

typedef struct {
    u16 keys;
    u16 aux;
    char pad[0x808 - 4];
    int pad2;
    int field_80c;
    int state;
} Ov002State;

extern Ov002State data_ov002_022ce870;

extern int Ov002_FindInHand(int a, int b);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandShowHandCard(void)
{
    int idx;
    int r;
    u16 aux;

    idx = (data_ov002_022ce870.keys & 0x8000) ? 1 : 0;
    aux = data_ov002_022ce870.aux;
    r = Ov002_FindInHand(idx, aux);

    switch (data_ov002_022ce870.state) {
    case 0:
        data_ov002_022ce870.state++;
        break;
    case 1:
        if (r >= 0) {
            func_ov002_0229acd0(0x11, idx, r, 0);
            data_ov002_022cf08c.players[idx & 1].slots[11].flags |= 4;
        }
        data_ov002_022ce870.state++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x11) == 0) {
            data_ov002_022ce870.field_80c = 0;
        }
        break;
    }
}
