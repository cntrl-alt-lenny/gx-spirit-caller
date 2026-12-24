#include "../game/ov002_duel.h"

struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
typedef struct { u16 bit0:1; u16 rest:15; } Bits;
struct State { char pad[0x5a8]; int state; };
struct Owner { int pad, player; };
extern struct State data_ov002_022ce1a8;

extern struct Owner data_ov002_022cd65c;

extern int Ov002_GetTargetCopy(struct Node0223def4 *, int);
extern int Ov002_FindFreeSpellZone(int);
extern int Ov002_FindInGrave(int, int);
extern int Ov002_CountFittingSlots(void *);
extern int Card_GetName(int);
extern void Ov002_FormatText(char *, int, int);
extern void func_ov002_021ae320(int, int);
extern void Ov002_StartSlotSelection(int, int, int);
extern int func_ov002_02257564(int, int, int);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueMoveCopyToSlot(int, int, int, int, int, int, int);
extern void Ov002_QueueLinkSlots(int, int, int, int);
extern void func_ov002_021b0b24(int, int);
#define PLAYER (((Bits *)((char *)self + 2))->bit0)
int Ov002_ResolveRollOut(struct Node0223def4 *self) {
    char buf[0x100];
    int id = Ov002_GetTargetCopy(self, 0);
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_FindFreeSpellZone(PLAYER) < 0) return 0;
        if (Ov002_FindInGrave(PLAYER, id) < 0) return 0;
        self->arr8[1] = id;
        if (Ov002_CountFittingSlots(self) != 0) return 0x7f;
        return 0;
    case 0x7f:
        Ov002_FormatText(buf, 0x45, Card_GetName(data_ov002_022cf08c.records[id].id));
        func_ov002_021ae320(PLAYER, (int)buf);
        Ov002_StartSlotSelection(PLAYER, 0x10d3, (int)func_ov002_02257564);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            int a = data_ov002_022cf08c.selectedPlayer;
            int sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            int slot = Ov002_FindFreeSpellZone(PLAYER);
            Ov002_QueueMoveCopyToSlot(PLAYER, 0xe, id, PLAYER, slot, 1, 0);
            Ov002_QueueLinkSlots(PLAYER, (u16)((u8)PLAYER | ((u8)slot << 8)), (u16)((u8)a | ((u8)sum << 8)), 0xb);
            if (PLAYER == data_ov002_022cd65c.player) func_ov002_021b0b24(0x30, 1);
            return 0;
        }
        return 0x7f;
    }
    return 0;
}
