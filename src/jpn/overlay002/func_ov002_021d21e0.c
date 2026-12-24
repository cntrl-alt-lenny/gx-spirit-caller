#include "../game/ov002_duel.h"

typedef struct { u16 player:1, kind:5, extra:8, a:1, b:1; } Packed;
typedef struct { u16 f0,f2; Packed f4; u16 f6; char pad[0x804]; int active,state; } State;
extern State data_ov002_022ce870;

extern int data_ov002_022cf088;

extern int data_ov002_022cd65c[];
extern void func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b1e40(int,int,int,int,int);
extern int func_ov002_021b3d48(int,int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern void Ov002_InitMonsterSlot(int,int,int *,int,int);
extern int Ov002_FindInHand(u32 a,u32 b);
extern void Ov002_RemoveCardAt(int player,int kind,int extra);
extern void Ov002_WriteSlotFlag(int,int,int,int);
extern int func_ov002_0229acd0(int,int,int,int);
extern int Ov002_IsScreenCommandBusy(int arg);
static inline int word(u16 hi,u16 lo) { return lo | (hi << 16); }
void func_ov002_021d21e0(void) {
 int player,card,id,kind,flag,index,side,bit;
 Packed input,p,q;
 player=(data_ov002_022ce870.f0 & 0x8000)?1:0;
 input=data_ov002_022ce870.f4;
 id=data_ov002_022ce870.f6 >> 1;
 bit=data_ov002_022ce870.f6 & 1;
 card=data_ov002_022ce870.f2;
 kind=input.kind;
 flag=input.a;
 side=input.b;
 index=Ov002_FindInHand(player,id);
 switch(data_ov002_022ce870.state) {
 case 0:
 func_ov002_0229acd0(0x44,player,card,flag);
 data_ov002_022ce870.state++;
 break;
 case 1:
 if(Ov002_IsScreenCommandBusy(0x44)) return;
 Ov002_CopyCardWord(&data_ov002_022cf088,(int *)&data_ov002_022cf08c.players[player&1].hand[index]);
 p.player=(u16)player;
 p.kind=11;
 p.extra=(u16)index;
 p.b=0;
 p.a=(u16)flag;
 q.player=(u16)player;
 q.kind=(u16)kind;
 q.extra=0;
 q.b=(u16)side;
 q.a=(u16)flag;
 Ov002_RemoveCardAt(p.player,p.kind,p.extra);
 Ov002_InitMonsterSlot(player,kind,&data_ov002_022cf088,side,flag);
 if(flag) Ov002_WriteSlotFlag(player,kind,2,1);
 func_ov002_0229acd0(0x18,word((u16)(flag?1:4),(u16)id),*(u16 *)&p,*(u16 *)&q);
 data_ov002_022ce870.state++;
 break;
 case 2:
 if(Ov002_SlotHasEffect(player,11,0x15c7)) {
 int value=func_ov002_021b3d48(player,11,0x15c7);
 func_ov002_021b1e40(player,kind,1,0x15c7,value);
 }
 if(bit) data_ov002_022cf08c.players[player&1].slots[11].flags |= 0x20000;
 if(data_ov002_022cf08c.phase==2)
 data_ov002_022cf08c.players[data_ov002_022cf08c.turnPlayer&1].slots[11].flags |= 0x100000;
 if(!flag) {
 if(player==data_ov002_022cd65c[1]) {
 func_ov002_021b0b24(0x15,1);
 func_ov002_021b0b24(0x1c,1);
 }
 func_ov002_0229acd0(0x1c,player,kind,side);
 }
 data_ov002_022ce870.state++;
 break;
 case 3:
 if(Ov002_IsScreenCommandBusy(0x1c)==0) data_ov002_022ce870.active=0;
 break;
 }
}
