typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { char pad[0xd30]; int state; } Control;
extern Control data_ov002_022d016c;
extern char gOv002_Battle[], gOv002_AttackSnapshot[], data_ov002_022cf1ac[], data_ov002_022cf1a4[], data_ov002_022cd73c[], data_ov002_022ce288[];
extern void Ov002_SaveAttackChoices(void *);
extern int Ov002_RecheckAttackChoices(void);
extern int Ov002_CountActiveCards(int);
extern int func_ov002_021b34f4(int,int,int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Card_IsElementalHero(int);
extern int Ov002_CountFaceUpMonstersWhere(int,int (*)(int));
extern int Ov002_IsUnaffectedByTrap(int,int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueShowCardEffect(int,int);
extern void Ov002_QueueRemoveSlotEffect(int,int,int,int);
extern int Ov002_IsCardActiveAt(int,int,int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueSetDuelFlag(int,int);
extern int Ov002_GetSlotCardId(int,int);
extern void Ov002_AddPlayerEffect(int,int,int,int);
extern void func_ov002_021b0c04(int,int);
extern int func_ov002_021e30b4(int,int,int);
extern void func_ov002_02244fe4(int,u32);
#define D(o) (*(int *)(gOv002_Battle+(o)))
#define S (data_ov002_022d016c.state)
#define IDX(v) ((((u32)(v)<<2)>>24)*2+(((u32)(v)<<18)>>31))
typedef struct { u32 id:13; u32 rest:19; } CardWord;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 top:2; char tail[16]; } Slot;
typedef struct { char header[0x30]; Slot slots[10]; char tail[0x770]; } Player;
extern char data_ov002_022cf16c[];
#define ACTIVE(h,f) (((h)&~(((f)>>6)&1))&~((((f)>>1)|((f)>>2))&1))
int Ov002_ResolveAttackDeclaration(int player) {
 int other = D(4);
 int opponent, changed, i;

 char *ids, *flags;
 switch (S) {
 case 0:
  Ov002_SaveAttackChoices(gOv002_AttackSnapshot);
  S++;
 case 1:
  if (Ov002_CountActiveCards(0x1469)) {
   char *r=data_ov002_022cf16c+(player&1)*0x868+0x30;
   u32 v;
   r=r+D(0x1c)*20;
   v=*(u32 *)r;
   Ov002_AddPlayerEffect(player,0x1469,1,(u16)IDX(v));
  }
  S++;
 case 2:
  {
   opponent=1-player;
   ids=(char *)data_ov002_022cf16c+((unsigned)opponent&1)*0x868+0x94;
   flags=(char *)data_ov002_022cf16c+((unsigned)opponent&1)*0x868+0x64;
   int zero=0;

   for(i=5;i<10;i++,ids+=20,flags+=20) {
    u32 v=*(u32 *)ids;
    if (((CardWord *)ids)->id==0x1381) {
     u32 f=*(u32 *)(flags+0x40);
     u16 h=*(u16 *)(flags+0x38);
     if(ACTIVE(h,f)) {
      if(func_ov002_021b34f4(player,D(0x1c),opponent,i)==0) {
       v=*(u32 *)ids;
       Ov002_QueueCardActivation(opponent,i,IDX(v));
       Ov002_QueueAddSlotEffect(player,D(0x1c),(u16)((unsigned char)opponent|((unsigned char)i<<8)),7,zero);
      }
     }
    }
   }
   changed=0;
   if(Ov002_SlotHasEffect(opponent,11,0x195f)) {
    if(Ov002_CountFaceUpMonstersWhere(opponent,Card_IsElementalHero)) {
     if(Ov002_IsUnaffectedByTrap(player,D(0x1c),1)==0) {
      Ov002_QueueShowCardEffect(opponent,0x195f);
      Ov002_QueueRemoveSlotEffect(opponent,11,0x195f,0);
      changed=1;
     }
    }
   }
   if(D(0x18)==0) {
    char *r=(char *)((Player *)data_ov002_022cf16c+((1-player)&1));
    char *p=r+0x30;
    for(i=0;i<=4;i++,r+=20,p+=20) {
     if(Ov002_IsCardActiveAt(opponent,i,0x19a8)) {
      if(*(u16 *)(r+0x36)==0) {
       if(!Ov002_SlotHasEffect(opponent,i,0xfb6)) {
        u32 v=*(u32 *)p;
        Ov002_QueueCardActivation(opponent,i,IDX(v));
        Ov002_QueueAddSlotEffect(opponent,i,0xfb6,2,0);
        changed=1;
       }
      }
     }
    }
   }
   if(changed) {
    Ov002_QueueCommand((u16)((player?0x8000:0)|0x20),(u16)D(0x1c),0,0);
    return 0;
   }
   S++;
   return 0;
  }
 case 3:
  if(Ov002_RecheckAttackChoices()) return 0;
  if(D(0x18)==0) {
   int off;
   u32 f;
   u16 h;
   Ov002_QueueSetDuelFlag(1,1);
   off=(player&1)*0x868;
   f=*(u32 *)(data_ov002_022cf1ac+off+D(0x1c)*20);
   h=*(u16 *)(data_ov002_022cf1a4+off+D(0x1c)*20);
   if(ACTIVE(h,f)) {
    int id=Ov002_GetSlotCardId(player,D(0x1c));
    switch(id) {
    case 0x18ab: case 0x18ac: case 0x18ad: case 0x1ab9:
     {
      char *r=(char *)data_ov002_022cf16c+off;
      char *p=r+0x30;
      u32 v;
      p=p+D(0x1c)*20;
      v=*(u32 *)p;
      Ov002_QueueCardActivation(player,D(0x1c),IDX(v));
      p=r+0x30;
      p=p+D(0x1c)*20;
      v=*(u32 *)p;
      Ov002_AddPlayerEffect(1-player,0x18ab,4,(u16)IDX(v));
     }
     break;
    }
   }
   if(player==*(int *)(data_ov002_022cd73c+4)) func_ov002_021b0c04(12,1);
  }
  {
   int enabled=0;
   int id=Ov002_GetSlotCardId(player,D(0x1c));
   switch(id) {
   case 0x158d: if(D(0x18)==0) enabled=1; break;
   case 0x1954: enabled=1; break;
   case 0x1aa0: if(D(0x18)==0) Ov002_QueueAddSlotEffect(player,D(0x1c),0x1aa0,2,0); break;
   }
   if(enabled) {
    Slot *card=&((Player *)data_ov002_022cf16c)[player&1].slots[D(0x1c)];
    int id=Ov002_GetSlotCardId(player,D(0x1c));
    int mode=D(0x18)==0?1:0;
    u32 cmd=((u32)player<<31)&0x80000000;
    u32 index=D(0x1c);
    u32 header=cmd|0x24200000|((index<<16)&0x1f0000);
    func_ov002_021e30b4(header|(u16)id,(u16)(card->value*2+card->bit),mode);
   }
  }
  if(D(8)==0) {
   int off=(other&1)*0x868;
   if(*(u16 *)(data_ov002_022cf1a4+off+D(0x20)*20)) {
    int enabled=0;
    int id=Ov002_GetSlotCardId(other,D(0x20));
    switch(id) {
    case 0x1a78: enabled=1; break;
    case 0x1aca: if(D(0x18)==0) enabled=1; break;
    }
    if(enabled) {
     Slot *card=(Slot *)(data_ov002_022cf16c+off+0x30+D(0x20)*20);
     int id=Ov002_GetSlotCardId(other,D(0x20));
     int mode=D(0x18)==0?1:0;
     u32 cmd=((u32)other<<31)&0x80000000;
     u32 index=D(0x20);
     u32 header=cmd|0x24200000|((index<<16)&0x1f0000);
     func_ov002_021e30b4(header|(u16)id,(u16)(card->value*2+card->bit),mode);
    }
   }
  }
  {
   char *r=(char *)data_ov002_022cf16c+(other&1)*0x868;
   char *ids=r+0x94;
   char *flags=r+0x64;
   u32 cmd=(((u32)other<<31)&0x80000000)|0x24200000;
   int i;
   for(i=5;i<10;i++,ids+=20,flags+=20) {
    int id=((CardWord *)ids)->id;
    switch(id) {
    case 0x13f9: case 0x153f: case 0x1931: {
     u32 f=*(u32 *)(flags+0x40);
     u16 h=*(u16 *)(flags+0x38);
     if(ACTIVE(h,f)) {
      int mode=D(0x18)==0?1:0;
      Slot *card=(Slot *)ids;
      u32 header=cmd|(((u32)i<<16)&0x1f0000);
      func_ov002_021e30b4(header|(u16)id,(u16)(card->value*2+card->bit),mode);
     }
     break;
    }
    }
   }
  }
  func_ov002_02244fe4(18,D(0x18)==0?1:0);
  *(int *)(data_ov002_022ce288+0x488)=0;
  S++;
  return 0;
 case 4:
  if(Ov002_RecheckAttackChoices()) return 0;
  if(*(int *)(data_ov002_022ce288+0x488)==0) return 1;
  func_ov002_02244fe4(19,0);
  *(int *)(data_ov002_022ce288+0x488)=0;
  return 0;
 }
 return 1;
}
