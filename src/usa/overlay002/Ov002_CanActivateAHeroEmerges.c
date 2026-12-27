#include "../game/ov002_duel.h"

typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Card_IsMonster(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int gOv002_Battle;

int Ov002_CanActivateAHeroEmerges(S021ff3bc *p, int unused1) {
    u32 i, count;
    int id;
    if (((u32)(*(u16 *)((char *)p + 2) << 20) >> 26) != 0x12) return 0;
    if (*(int *)((char *)p + 0x14) == 0) return 0;
    if (gOv002_Battle == p->bit0) return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, unused1) == 0) return 0;
    count = data_ov002_022cf08c.players[p->bit0 & 1].handCount;
    for (i = 0; i < count; i++) {
        id = data_ov002_022cf08c.players[p->bit0 & 1].hand[i].id;
        if (Card_IsMonster(id) != 0) {
            if (func_ov002_021ca360(p->bit0, id) != 0) return 1;
        }
        count = data_ov002_022cf08c.players[p->bit0 & 1].handCount;
    }
    return 0;
}
