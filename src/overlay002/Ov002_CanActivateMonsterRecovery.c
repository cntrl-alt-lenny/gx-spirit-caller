#include "game/ov002_areas.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 pad0;
    u16 side : 1;
    u16 rest1 : 15;
    u16 lo : 6;
    u16 val : 9;
    u16 hi : 1;
} Arg;

typedef struct {
    u32 lo : 13;
    u32 b13 : 1;
    u32 mid : 8;
    u32 top8 : 8;
    u32 hi : 2;
} Ent;

typedef struct {
    char pad[0xc];
    u32 count;
    char pad2[0x120 - 0x10];
    Ent ents[1];
    char pad3[0x868 - 0x124];
} Side;

extern Side data_ov002_022cf16c[];
extern char data_ov002_022cf178[];
extern int Ov002_CountMonsters(int side);
extern Ent *Ov002_GetCardWord(int player, int area, int index);

int Ov002_CanActivateMonsterRecovery(Arg *arg) {
    u32 cnt;
    u32 i;
    u32 off;
    int side;
    int s;

    if (Ov002_CountMonsters(arg->side) == 0) {
        return 0;
    }
    side = arg->side;
    cnt = *(u32 *)(data_ov002_022cf178 + (side & 1) * 0x868);
    i = 0;
    if (i < cnt) {
        off = i;
        do {
            Ent *e;
            s = arg->side;
            e = (Ent *)((char *)data_ov002_022cf16c[s & 1].ents + off);
            if (arg->val != e->top8 * 2 + e->b13) {
                side = s;
                if (s != Ov002_GetCardWord(s, HAND, i)->b13) {
                    return 0;
                }
            }
            i++;
            off += 4;
        } while (i < data_ov002_022cf16c[side & 1].count);
    }
    return 1;
}
