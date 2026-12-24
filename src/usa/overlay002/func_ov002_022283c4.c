#include "../game/ov002_duel.h"

typedef struct { u16 f0; struct { u16 side:1, idx:5, pad:6, mode:2, rest:2; } f2; struct { u16 pad:6, val:9, rest:1; } f4; char tail[18]; } Self;
struct Node0223def4 { char _pad[8]; u16 arr8[5]; u16 f18; };

extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_FindFreeSpellZone(int self);
extern int func_ov002_021e788c(Self *self, int player, int idx);
extern void Ov002_QueueMoveCopyToSlot(int arg0,int arg1,int arg2,int arg3,int arg4,int arg5,int arg6);
extern void Ov002_QueueLinkSlots(int a,int b,int c,int d);
int func_ov002_022283c4(Self *self) {
    unsigned int side = self->f2.side;
    unsigned int idx = self->f2.idx;
    unsigned int val = self->f4.val;
    Ov002Slot *p = &data_ov002_022cf08c.players[side & 1].slots[idx];
    int id, slot, dest;
    Self cmd;
    int *z;
    if (val != p->card.index * 2 + p->card.player) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[idx].active == 0) return 0;
    id = Ov002_GetTargetCopy((struct Node0223def4 *)self, 0);
    slot = Ov002_FindInGrave(self->f2.side, id);
    dest = Ov002_FindFreeSpellZone(self->f2.side);
    z = (int *)&cmd;
    z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
    if (dest < 0) return 0;
    if (slot < 0) return 0;
    cmd.f2.side = self->f2.side;
    cmd.f2.idx = 11;
    cmd.f2.mode = 0;
    cmd.f0 = data_ov002_022cf08c.players[self->f2.side & 1].grave[slot].id;
    cmd.f4.val = (u16)id;
    if (func_ov002_021e788c(&cmd, self->f2.side, self->f2.idx) == 1) {
        Ov002_QueueMoveCopyToSlot(self->f2.side,14,id,self->f2.side,dest,1,0);
        Ov002_QueueLinkSlots(self->f2.side,(u16)((u8)self->f2.side | ((u8)dest << 8)),(u16)((u8)self->f2.side | ((u8)self->f2.idx << 8)),10);
    }
    return 0;
}
