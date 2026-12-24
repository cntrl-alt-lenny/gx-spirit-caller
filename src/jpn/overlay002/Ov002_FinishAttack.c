typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Word { u32 id:13; u32 flag:1; u32 rest:8; u32 value:8; u32 tail:2; };
struct Card { struct Word packed; u16 x,busy,active,next; int extra; u32 flags; };
struct Row {char head[0x30]; struct Card cards[11]; char tail[0x75c];};
#define ACTIVE(c) (((c).active & ~(((c).flags>>6)&1)) & ~((((c).flags>>1)|((c).flags>>2))&1))
struct Attack { int x,index,y,power,id; char pad[0x24]; };
struct Duel { int player,other,mode; char pad[0xc]; int flag,slot,otherSlot; char gap[0x78]; int active1; char gap2[8]; int owner1; char gap3[4]; int active2; char gap4[8]; int owner2; };
struct State {char pad[0xcec]; int player; char gap[0x3c]; int step,sub,next;};
struct Node {u16 key; u16 kind:4; u16 pad:12; u16 arg; u16 next;};
extern struct Attack gOv002_BattleSides[];
extern struct Duel gOv002_Battle;
extern struct State data_ov002_022d008c;
extern struct Node data_ov002_022d0570[];
extern char data_ov002_022cf08c[],data_ov002_022cf0c2[],data_ov002_022cf0c4[],data_ov002_022cf0c6[],data_ov002_022cf0c8[],data_ov002_022cf0cc[];
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_SlotHasEffectValue(int,int,int,int);
extern int func_ov002_021b3f74(int,int,int,int);
extern int Ov002_CountCounters1439(int a, int b);
extern int Ov002_IsCardActiveAt(int,int,int);
extern int Ov002_PassesAttackRestrictions(int,int,int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int Ov002_QueueChangePosition(int,int,int,int,int,int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int func_ov002_021e2fc4(int,int,int);
extern int Ov002_IsLastTurnBattle(void);
extern int func_ov002_0229acd0(int,int,int,int);
#define D gOv002_Battle
#define S data_ov002_022d008c
#define WORD(off,i) (*(struct Word *)((data_ov002_022cf08c+(off)+0x30)+(i)*20))
#define H(sym,off,i) (*(u16 *)((sym)+(off)+(i)*20))
#define F(off,i) (*(u32 *)(data_ov002_022cf0cc+(off)+(i)*20))
#define A(off,i) ((H(data_ov002_022cf0c4,off,i)&~((F(off,i)>>6)&1))&~(((F(off,i)>>1)|(F(off,i)>>2))&1))
#define POWER(w) ((w).value*2+(w).flag)
#define EVENT(p,i,id) (((((u32)(p)<<31)&0x80000000)|0x200000|(((u32)(i)<<16)&0x1f0000))|(u16)(id))
int Ov002_FinishAttack(int a) {
 struct Attack *self=&gOv002_BattleSides[a];
 int off=(a&1)*0x868;
 struct Attack *other=&gOv002_BattleSides[1-a];
 int index=self->index;
 int b=D.other;
 int valid=0;
 int otherValid;
 int otherOff;
 if(self->power==POWER(WORD(off,index))) {if(H(data_ov002_022cf0c4,off,self->index)!=0) valid=1;}
 otherOff=(b&1)*0x868;
 otherValid=0;
 if(other->power==POWER(WORD(otherOff,other->index))) {if(H(data_ov002_022cf0c4,otherOff,other->index)!=0) otherValid=1;}
 switch(S.sub) {
 case 0:
 func_ov002_021e2a4c();
 if(valid) {
  if(A(off,D.slot) && (self->id==0x14d6 || self->id==0x1993) && Ov002_SlotHasEffect(a,D.slot,0x14d6) && H(data_ov002_022cf0c2,off,D.slot)==0) {
   Ov002_QueueCardActivation(a,D.slot,self->power);
   Ov002_QueueChangePosition(a,D.slot,0,0,self->id,0);
  }
 }
 if(D.mode==0 && otherValid) {
  if(A(otherOff,D.otherSlot) && other->id==0x129c && H(data_ov002_022cf0c4,otherOff,D.otherSlot)!=0 && H(data_ov002_022cf0c2,otherOff,D.otherSlot)!=0 && Ov002_SlotHasEffect(b,D.otherSlot,other->id)) {
   Ov002_QueueCardActivation(b,D.otherSlot,other->power);
   Ov002_QueueChangePosition(b,D.otherSlot,0,1,other->id,0);
  }
 }
 if(func_ov002_021b3f74(b,D.otherSlot,0x18cd,4)) Ov002_DestroySlotByCardId(b,D.otherSlot,1,0x18cd);
 if(func_ov002_021b3f74(a,D.slot,0x18cd,4)) Ov002_DestroySlotByCardId(a,D.slot,1,0x18cd);
 switch(self->id) {
 case 0x1441: case 0x1700: case 0x1703: case 0x170d: case 0x170e: case 0x19a6:
  if(D.mode==0 && otherValid && Ov002_SlotHasEffect(b,D.otherSlot,self->id))
   func_ov002_021e2fc4(EVENT(a,D.slot,self->id),(u16)self->power,(u16)((u8)b|((u8)D.otherSlot<<8)));
  break;
 case 0x1837: case 0x1913: case 0x1962: case 0x19bf:
  if(valid && A(off,D.slot) && Ov002_SlotHasEffect(a,D.slot,self->id)) {
   if(*(int *)(data_ov002_022cf0c8+off+D.slot*20)!=0) func_ov002_021e2fc4(EVENT(a,D.slot,self->id),(u16)self->power,0);
   else Ov002_DestroySlotByCardId(a,D.slot,0,0);
  }
  break;
 case 0x19c7:
  if(Ov002_SlotHasEffectValue(a,11,self->id,self->power)) {
   int idx=valid?D.slot:16;
   int p=valid?a:(self->power&1);
   func_ov002_021e2fc4(EVENT(p,idx,self->id),(u16)self->power,0);
  }
  break;
 case 0x1a52: case 0x1a7a: case 0x1ab9:
  if(valid) func_ov002_021e2fc4(EVENT(a,D.slot,self->id),(u16)self->power,0);
  break;
 }
 if(valid) {
  int next=H(data_ov002_022cf0c6,off,D.slot);
  if(next) do {
   struct Node *node=&data_ov002_022d0570[next];
   int kind=node->kind;
   next=node->next;
   if(kind==10) {
    int p=(u8)node->key;
    int idx=(u8)(node->key>>8);
    int id=((struct Row *)(data_ov002_022cf08c+(p&1)*0x868))->cards[idx].packed.id;
    if(ACTIVE(((struct Row *)(data_ov002_022cf08c+(p&1)*0x868))->cards[idx])) {
     switch(id) {
     case 0x1a9e: case 0x1abc: case 0x1b1c:
      func_ov002_021e2fc4(EVENT(p,idx,id),(u16)POWER(((struct Row *)(data_ov002_022cf08c+(p&1)*0x868))->cards[idx].packed),0);
      break;
     case 0x143a:
      if(a==p && D.mode==0 && a!=b && otherValid && Ov002_CountCounters1439(b,D.otherSlot)) {
       if((D.owner1==a && D.active1!=0)||(D.owner2==a && D.active2!=0)) {
        Ov002_QueueCardActivation(p,idx,POWER(((struct Row *)(data_ov002_022cf08c+(p&1)*0x868))->cards[idx].packed));
        Ov002_QueueAddSlotEffect(b,D.otherSlot,0x143a,5,(u16)a);
       }
      }
      break;
     }
    }
   }
  } while(next);
 }
 {
  int i;
  for(i=0;i<2;i++) if(Ov002_IsCardActiveAt(i,10,0x143e)) {
   int row=(i&1)*0x868;
   func_ov002_021e2fc4(((((u32)i<<31)&0x80000000)|(((u32)(i!=S.player)<<24)&0x1000000))|0x2a143e,(u16)POWER(WORD(row,10)),0);
  }
 }
 if(D.mode==0) {
  switch(other->id) {
  case 0x1441: case 0x1700: case 0x1703: case 0x170d: case 0x170e: case 0x1749: case 0x19a6:
   if(valid && Ov002_SlotHasEffect(a,D.slot,other->id))
    func_ov002_021e2fc4(EVENT(b,D.otherSlot,other->id),(u16)other->power,(u16)((u8)a|((u8)D.slot<<8)));
   break;
  case 0x1837: case 0x1913: case 0x1962: case 0x19bf:
   if(otherValid && A(otherOff,D.otherSlot) && Ov002_SlotHasEffect(b,D.otherSlot,other->id)) {
    if(*(int *)(data_ov002_022cf0c8+otherOff+D.otherSlot*20)!=0) func_ov002_021e2fc4(EVENT(b,D.otherSlot,other->id),(u16)other->power,0);
    else Ov002_DestroySlotByCardId(b,D.otherSlot,0,0);
   }
   break;
  case 0x19c7:
   if(Ov002_SlotHasEffectValue(b,11,other->id,other->power)) {
    int idx=otherValid?D.otherSlot:16;
    int p=otherValid?b:(other->power&1);
    func_ov002_021e2fc4(EVENT(p,idx,other->id),(u16)other->power,0);
   }
   break;
  case 0x1a52:
   if(otherValid) func_ov002_021e2fc4(EVENT(b,D.otherSlot,other->id),(u16)other->power,0);
   break;
  }
  if(otherValid) {
   int next=H(data_ov002_022cf0c6,otherOff,D.otherSlot);
   if(next) do {
    struct Node *node=&data_ov002_022d0570[next];
    int kind=node->kind;
    next=node->next;
    if(kind==10) {
     int p=(u8)node->key;
     int idx=(u8)(node->key>>8);
     int id=((struct Row *)(data_ov002_022cf08c+(p&1)*0x868))->cards[idx].packed.id;
     if(ACTIVE(((struct Row *)(data_ov002_022cf08c+(p&1)*0x868))->cards[idx])) {
      switch(id) { case 0x1abc: case 0x1b1c: func_ov002_021e2fc4(EVENT(p,idx,id),(u16)POWER(((struct Row *)(data_ov002_022cf08c+(p&1)*0x868))->cards[idx].packed),0); break; }
     }
    }
   } while(next);
  }
 }
 func_ov002_021e2b6c();
 S.sub++;
 return 0;
 case 1:
 Ov002_QueueCommand(30,0,0,0);
 if(Ov002_IsLastTurnBattle()) { S.step=12; S.sub=0; S.next=0; return 0; }
 if(func_ov002_021b3f74(a,D.slot,0x16cb,4) && !((F(off,D.slot)>>23)&1) && Ov002_PassesAttackRestrictions(a,D.slot,1)) {
  Ov002_QueueAddSlotEffect(a,D.slot,0x16cb,4,0);
  S.step=2; S.sub=0; D.flag=1;
  func_ov002_0229acd0(11,D.slot,1-D.player,-1);
  return 0;
 }
 S.sub++;
 return 0;
 default:
 S.step=1; S.sub=0; return 0;
 }
}
