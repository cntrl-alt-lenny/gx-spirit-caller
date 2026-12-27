#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 id:13; u32 bit13:1; u32 pad:8; u32 kind:8; u32 rest:2; u32 unused[4]; } Entry;
typedef struct { u32 id:13; u32 bit13:1; u32 pad:8; u32 kind:8; u32 rest:2; u16 f4,f6,f8,next; } Obj;
struct Input { u16 index:16; u16 kind:4; u16 rest:12; };
typedef struct { struct Input input; u16 unused; u16 next; } Link;
extern char data_ov002_022cf08c[], data_ov002_022cf0c4[], data_ov002_022cf0cc[];
extern Link data_ov002_022d0570[];
extern struct { char pad[0xcec]; int player; } data_ov002_022d008c;
extern int Card_IsToon(int id);
extern int Card_IsSpirit(int id);
extern int Ov002_GetSlotCardId(int player,int slot);
extern int Ov002_GetBattleCardIdBeforeAliases(Obj *p);
extern int Ov002_CanOpposingCardDestroySlot(int a,int b,int c,int d,int e);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_GetSlotLinkKind(int player,int slot,int sourcePlayer,int sourceSlot);
extern int Ov002_GetEquippedSlot(int player,int slot);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int Ov002_ClassifyDependentDeparture(struct Input *node,int enabled,int modeBit24);
extern int Ov002_HasActiveBackRowCard(int player,int val);
extern int Ov002_QueueSlotDeparture(int side,int slot,int kind,int flags,int cause);
#define MASK(a,b) (*(u16 *)(data_ov002_022cf0c4+(a&1)*0x868+b*20))
#define FLAGS(a,b) (*(u32 *)(data_ov002_022cf0cc+(a&1)*0x868+b*20))
#define CARD(a,b) ((Entry *)(data_ov002_022cf08c+(a&1)*0x868+0x30+b*20))
#define ACTIVE(a,b) (MASK(a,b)&~((FLAGS(a,b)>>6)&1)&~(((FLAGS(a,b)>>1)|(FLAGS(a,b)>>2))&1))
void Ov002_QueueDependentDepartures(Obj *self,int a,int b,int mode)
{
 int turn,turn2,turn3,turn4;
 int id=Ov002_GetBattleCardIdBeforeAliases(self);
 int allow=(mode&8)==0;
 int enabled=(mode&2)!=0;
 int extra=(mode&4)!=0;
 int special=(mode&0x1000000)!=0;
 Link *p;
 int inherited;
 u16 next;
 switch(id) {
 case 0x12be:
  if(allow && enabled) {
   for(turn=0;turn<2;turn++) {
    int side=data_ov002_022d008c.player^turn;
    int j;
    char *p=data_ov002_022cf08c+(side&1)*0x868;
    for(j=0;j<5;p+=20,j++) {
     u32 f=*(u32 *)(p+0x40); u16 h=*(u16 *)(p+0x38);
     if(h&~((f>>6)&1)&~(((f>>1)|(f>>2))&1)) {
      if(Card_IsToon(Ov002_GetSlotCardId(side,j))!=0)
       Ov002_QueueSlotDeparture(side,j,GRAVE,(side!=a?1:0)+2,id);
     }
    }
   }
  }
  break;
 case 0x137d: case 0x16a2: case 0x1768: case 0x17b7: case 0x1a36: case 0x1a42: case 0x1a7e: case 0x1a9b: case 0x1b65:
  if(CARD(a,b)->id!=0 && ACTIVE(a,b)) {
   Entry *p;
   int i,j;
   for(i=0;i<2;i++) {
    for(j=0,p=CARD(i,0);j<=10;p++,j++) {
     if(Ov002_GetSlotLinkKind(i,j,a,b)!=0 && p->id!=0 && Ov002_CanOpposingCardDestroySlot(i,j,id,b,1)!=0)
      Ov002_QueueSlotDeparture(i,j,GRAVE,(i!=a?1:0)+2,id);
    }
   }
  }
  break;
 case 0x17bf:
  if(CARD(a,b)->id!=0 && ACTIVE(a,b)) {
   char *p=data_ov002_022cf08c+(a&1)*0x868;
   int j;
   for(j=0;j<5;j++,p+=20) {
    int v=Ov002_GetSlotCardId(a,j);
    if((v==0x17c7 || (u32)v==0x17c8) && *(u16 *)(p+0x38)!=0)
     Ov002_QueueSlotDeparture(a,j,REMOVED,2,id);
   }
  }
  break;
 case 0x1366: case 0x1880: case 0x1881: case 0x19d7:
  if(!enabled) break;
 case 0x12d3: case 0x15e6: case 0x1625:
  if(CARD(a,b)->id!=0 && ACTIVE(a,b)) {
   int pair=Ov002_GetEquippedSlot(a,b);
   if(pair!=0xffff) {
    int x=(u8)pair, y=(u8)(pair>>8);
    if(CARD(x,y)->id!=0 && MASK(x,y)!=0) {
     if(id==0x1625 || id==0x1880 || (u32)id==0x1881)
      Ov002_QueueSlotDeparture(x,y,REMOVED,x!=a?1:0,id);
     else if(Ov002_CanOpposingCardDestroySlot(x,y,id,b,1)!=0)
      Ov002_QueueSlotDeparture(x,y,GRAVE,(x!=a?1:0)+2,id);
    }
   }
  }
  break;
 case 0x1468: case 0x1497: case 0x1498: case 0x1499: case 0x149a:
  if(b>=5 && MASK(a,b)!=0 && Ov002_HasActiveBackRowCard(a,0x1468)!=0) {
   char *base=data_ov002_022cf08c+(a&1)*0x868;
   Entry *p=(Entry *)(base+0x94); char *q=base+0x64;
   int i;
   for(i=5;i<10;p++,q+=20,i++) {
    if(i!=b && p->id!=0 && *(u16 *)(q+0x38)!=0) {
     switch(p->id) {
      case 0x1468: case 0x1497: case 0x1498: case 0x1499: case 0x149a:
       Ov002_QueueSlotDeparture(a,i,GRAVE,0,0x1468); break;
     }
    }
   }
  }
  break;
 case 0x17ad: case 0x17ae: case 0x17af:
  if(b>=5 && MASK(a,b)!=0 && Ov002_HasActiveBackRowCard(a,0x17af)!=0) {
   char *base=data_ov002_022cf08c+(a&1)*0x868;
   Entry *p=(Entry *)(base+0x94); char *q=base+0x64;
   int i;
   for(i=5;i<10;p++,q+=20,i++) {
    if(i!=b && p->id!=0 && *(u16 *)(q+0x38)!=0) {
     if(p->id==0x17ad || (int)p->id==0x17ae || p->id==0x17af)
      Ov002_QueueSlotDeparture(a,i,GRAVE,0,0x17af);
    }
   }
  }
  break;
 case 0x150e:
  if(b>=5 && ACTIVE(a,b)) {
   char *p; Entry *q;
   int side,j;
   for(turn4=0;turn4<2;turn4++) {
    side=data_ov002_022d008c.player^turn4;
    p=data_ov002_022cf08c+(side&1)*0x868; q=(Entry *)(p+0x30);
    for(j=0;j<5;p+=20,q++,j++) {
     if(*(u16 *)(p+0x38)!=0 && Card_IsSpirit(q->id)!=0)
      Ov002_QueueSlotDeparture(side,j,HAND,side!=a?1:0,0x150e);
    }
   }
  }
  break;
 case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e:
  if(self->f8!=0) {
   int side,j,i;
   for(i=0;i<2;i++) {
    side=data_ov002_022d008c.player^i;
    for(j=0;j<5;j++) {
     if(Ov002_SlotHasEffect(side,j,id)!=0)
      Ov002_QueueSlotDeparture(side,j,GRAVE,(side!=a?1:0)+2,id);
    }
   }
  }
  break;
 case 0x1a7c:
  if(b>=5 && ACTIVE(a,b)) {
   Entry *p=CARD(a,0);
   int side,j;
   for(turn3=0;turn3<2;turn3++) {
    side=data_ov002_022d008c.player^turn3;
    for(j=0;j<5;j++) {
     if(Ov002_SlotHasEffectValue(side,j,id,p[b].kind*2+p[b].bit13)!=0)
      Ov002_QueueSlotDeparture(side,j,HAND,side!=a?1:0,id);
    }
   }
  }
  break;
 case 0x1a95: {
  Entry *p;
  int side,j;
  for(turn2=0;turn2<2;turn2++) {
   side=data_ov002_022d008c.player^turn2;
   p=CARD(side,0);
   for(j=0;j<=10;p++,j++) {
    if((Ov002_GetSlotLinkKind(side,j,a,b)!=0 || Ov002_SlotHasEffectValue(side,j,id,self->kind*2+self->bit13)!=0) && p->id!=0 && Ov002_CanOpposingCardDestroySlot(side,j,id,b,0)!=0)
     Ov002_QueueSlotDeparture(side,j,GRAVE,(side!=a?1:0)+2,id);
   }
  }
  break; }
 }
 next=self->next;
 if(next==0) return;
 inherited=mode&0x400000;
 do {
  p=&data_ov002_022d0570[next];
  int result=Ov002_ClassifyDependentDeparture(&p->input,enabled,special);
  next=p->next;
  if(result!=0) {
   int pair=p->input.index;
   int x=(u8)pair, y=(u8)(pair>>8);
   int recurseMode=result==1?2:0;
   Ov002_QueueSlotDeparture(x,y,GRAVE,recurseMode+(enabled<<20)+(extra<<21)+inherited,0);
  }
 } while(next!=0);
}
