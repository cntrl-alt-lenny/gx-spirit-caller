#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Card { u16 id; u16 side:1; u16 rest:15; u16 pad:6; u16 number:9; u16 last:1; };
struct node { char _pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer,int area,int copy,int targetPlayer,int slot,
        int faceUp,int battlePosition);
extern void func_ov002_021d5c58(int a, int b, int c);
extern int Ov002_IsUnaffectedBySpell(int a,int b,int c);
extern int Ov002_CanChangeControl(int self,int idx,int id);
extern void Ov002_RequestChangeControl(int player,int slot);
int Ov002_ResolveDarkNecrofear(struct Card *self) {
    int side, kind, dest;
    int pair;
    if (Ov002_FindInGrave(self->side,self->number)<0) return 0;
    if (Ov002_FindFreeSpellZone(self->side)==-1) return 0;
    if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
        pair=Ov002_GetTargetSlot((struct node *)self,0);
        side=(u8)pair;
        kind=(u8)((u16)pair>>8);
        if (side!=self->side && data_ov002_022cf08c.players[side&1].slots[kind].card.id!=0 && data_ov002_022cf08c.players[side&1].slots[kind].active!=0) {
            dest=Ov002_FindFreeSpellZone(self->side);
            Ov002_QueueMoveCopyToSlot(self->side,GRAVE,self->number,self->side,dest,1,0);
            func_ov002_021d5c58(self->side,(u16)((u8)self->side|((u8)dest<<8)),(u16)((u8)side|((u8)kind<<8)));
            if (side!=self->side && Ov002_IsUnaffectedBySpell(side,kind,side!=self->side)==0 && Ov002_CanChangeControl(side,kind,self->id)!=0) Ov002_RequestChangeControl(side,kind);
        }
    }
    return 0;
}
