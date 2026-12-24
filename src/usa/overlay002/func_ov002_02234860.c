#include "../game/ov002_duel.h"

struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
typedef struct { u16 bit0:1; u16 rest:15; } Bits;
struct State { char pad[0x5a8]; int state; };
struct Owner { int pad, player; };
extern struct State data_ov002_022ce1a8;

extern struct Owner data_ov002_022cd65c;

extern int func_ov002_0223de04(struct Node0223def4 *, int);
extern int func_ov002_021bcf50(int);
extern int func_ov002_021b98d4(int, int);
extern int func_ov002_022576f4(void *);
extern int func_0202b0ac(int);
extern void func_ov002_0229cd4c(char *, int, int);
extern void func_ov002_021ae320(int, int);
extern void func_ov002_02259274(int, int, int);
extern int func_ov002_02257564(int, int, int);
extern int func_ov002_0225930c(void);
extern void func_ov002_021d8324(int, int, int, int, int, int, int);
extern void func_ov002_021d5c68(int, int, int, int);
extern void func_ov002_021b0b24(int, int);
#define PLAYER (((Bits *)((char *)self + 2))->bit0)
int func_ov002_02234860(struct Node0223def4 *self) {
    char buf[0x100];
    int id = func_ov002_0223de04(self, 0);
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021bcf50(PLAYER) < 0) return 0;
        if (func_ov002_021b98d4(PLAYER, id) < 0) return 0;
        self->arr8[1] = id;
        if (func_ov002_022576f4(self) != 0) return 0x7f;
        return 0;
    case 0x7f:
        func_ov002_0229cd4c(buf, 0x45, func_0202b0ac(data_ov002_022cf08c.records[id].id));
        func_ov002_021ae320(PLAYER, (int)buf);
        func_ov002_02259274(PLAYER, 0x10d3, (int)func_ov002_02257564);
        return 0x7e;
    case 0x7e:
        if (func_ov002_0225930c() != 0) {
            int a = data_ov002_022cf08c.selectedPlayer;
            int sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            int slot = func_ov002_021bcf50(PLAYER);
            func_ov002_021d8324(PLAYER, 0xe, id, PLAYER, slot, 1, 0);
            func_ov002_021d5c68(PLAYER, (u16)((u8)PLAYER | ((u8)slot << 8)), (u16)((u8)a | ((u8)sum << 8)), 0xb);
            if (PLAYER == data_ov002_022cd65c.player) func_ov002_021b0b24(0x30, 1);
            return 0;
        }
        return 0x7f;
    }
    return 0;
}
