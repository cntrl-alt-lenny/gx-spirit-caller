#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side : 1;
    u16 pad2 : 15;
    u16 pad4 : 2;
    u16 blocked : 1;
    u16 pad5 : 13;
} S;
typedef struct { char pad[0x5a8]; int state; } State;
extern State data_ov002_022ce1a8;

extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void func_ov002_0226afa4(int arg0, int arg1);
extern void func_ov002_0226b084(int arg0, int arg1, int arg2);
extern int Ov002_FindInGrave(int player, int id);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int Ov002_ResolveGilasaurus(S *p) {
    if (p->blocked) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_ListCards(1 - p->side, p->id, 0) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(1 - p->side) == 0) return 0;
        if (Ov002_CanSpecialSummon(1 - p->side) == 0) return 0;
        func_ov002_0226afa4(1 - p->side, p->id);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.replyValues[0] == 0) return 0;
        func_ov002_0226b084(1 - p->side, p->id, 0);
        return 0x7e;
    case 0x7e:
        {
            int idx;
            int side = 1 - p->side;
            idx = Ov002_FindInGrave(side, data_ov002_022cf08c.replyValues[0]);
            idx = (int)&data_ov002_022cf08c.players[side & 1].grave[idx];
            func_ov002_0227acc8(side, (void *)idx, 1, 0);
            return 0x7d;
        }
    }
    return 0;
}
