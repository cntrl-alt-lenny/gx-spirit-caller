typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Bits { u32 id:13; u32 flag:1; u32 pad:8; u32 idx:8; u32 rest:2; };
struct Slot { u32 pad[14]; u16 h38; u16 pad3a; int w3c; u32 w40; };
struct Ctx { char pad[0xcec]; int w; };
struct Node { u16 id; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; u16 low:6; u16 index:9; u16 high:1; u16 f6; int extra[4]; };
extern char data_ov002_022cf08c[];
extern struct Ctx data_ov002_022d008c;
extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetSlotEffectValue(int arg0,int arg1,int arg2);
extern int Ov002_IsTrapMonster(int a0,int a1);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueRemoveSlotEffect(int a,int b,int c,int d);
extern int Ov002_DestroySlot(int a,int b,int c);
extern int Ov002_SendSlotToGraveByCardId(int p,int slot,int q,u16 v);
extern int func_ov002_021dec64(int a,int b,int c,int d,int e);
extern void Ov002_QueueSetSlotFlag(int a,int b,int c,int d);
int func_ov002_022554bc(void) {
 int i,player,j,id,pair,dest;
 struct Bits *q;
 struct Slot *p;
 char *base;
 for(i=0;i<2;i++) {
  player=data_ov002_022d008c.w ^ i;
  p=(struct Slot *)((player&1)*0x868+data_ov002_022cf08c);
  q=(struct Bits *)((char *)p+0x30);
  for(j=0;j<=4;j++) {
   id=q->id;
   if(Ov002_IsTrapMonster(player,j)) {
    pair=Ov002_GetSlotEffectValue(player,j,0x1472);
    if((u8)pair==player) {
     struct Node n={0};
     dest=(u8)((u16)pair>>8);
     n.index=(u16)(q->idx*2+q->flag);
     n.owner=(u16)player;
     n.slot=(u16)j;
     n.id=id;
     n.mode=1;
     if(dest<0 || ((struct Bits *)(data_ov002_022cf08c+(player&1)*0x868+dest*0x14+0x30))->id) {
      Ov002_DestroySlot((int)&n,player,j);
      return 1;
     }
     if(p->h38==0) {
      func_ov002_021dec64((int)&n,player,j,player,dest);
      Ov002_QueueSetSlotFlag(player,dest,20,1);
      return 1;
     }
     if((p->w40>>6)&1) {
      if(Card_GetIcon(id)==4) func_ov002_021dec64((int)&n,player,j,player,dest);
      else Ov002_SendSlotToGraveByCardId(player,j,0,0);
      return 1;
     }
    } else {
     Ov002_QueueRemoveSlotEffect(player,j,0x1472,1);
     Ov002_QueueAddSlotEffect(player,j,0x1472,5,(u16)((u8)player|((u8)(Ov002_FindFreeSpellZone(player)<0?0:Ov002_FindFreeSpellZone(player))<<8)));
    }
   }
   q=(struct Bits *)((char *)q+0x14);
   p=(struct Slot *)((char *)p+0x14);
  }
 }
 return 0;
}


