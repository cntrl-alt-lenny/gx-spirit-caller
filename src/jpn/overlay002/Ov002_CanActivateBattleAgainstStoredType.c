#include "../game/ov002_slot_stats.h"
#include "../game/ov002_duel.h"
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 f0;
    u16 bit0 : 1;
    u16 idx : 5;
    u16 kind : 6;
    u16 pad : 4;
} Obj;

typedef struct {
    int a;
    int b;
    int pad[5];
    int c;
    int d;
} Pair;

extern char gOv002_Duel_SlotCounter[];
extern Pair gOv002_Battle;

int Ov002_CanActivateBattleAgainstStoredType(Obj *self) {
    int val = (int)gOv002_Duel.players[self->bit0 & 1].slots[self->idx].counter;
    u32 bit = self->bit0;
    u32 idx = self->idx;
    int r;

    if (self->kind != 13) {
        return 1;
    }
    if (gOv002_Battle.a == bit && gOv002_Battle.c == idx) {
        r = Ov002_GetSlotType(gOv002_Battle.b, gOv002_Battle.d);
        if (r != 0 && r == val) {
            return 1;
        }
        return 0;
    }
    if (gOv002_Battle.b == bit && gOv002_Battle.d == idx) {
        r = Ov002_GetSlotType(gOv002_Battle.a, gOv002_Battle.c);
        if (r != 0 && r == val) {
            return 1;
        }
        return 0;
    }
    return 0;
}
