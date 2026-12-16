typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { char pad[0xd30]; int state; } Control;
extern Control data_ov002_022d016c;
extern char data_ov002_022cd3f4[], data_ov002_022cd4e0[], data_ov002_022cf1ac[], data_ov002_022cf1a4[], data_ov002_022cd73c[], data_ov002_022ce288[];
extern void func_ov002_0225a578(void *);
extern int func_ov002_0225a66c(void);
extern int func_ov002_021bb068(int);
extern int func_ov002_021b34f4(int,int,int,int);
extern int func_ov002_021b3ecc(int,int,int);
extern int func_0202eac8(int);
extern int func_ov002_021bc000(int,int (*)(int));
extern int func_ov002_021c1e20(int,int,int);
extern void func_ov002_021df62c(int,int,int);
extern int func_ov002_021d59cc(int,int,int,int,u16);
extern void func_ov002_021df6d4(int,int);
extern void func_ov002_021d5b80(int,int,int,int);
extern int func_ov002_021baca8(int,int,int);
extern void func_ov002_021d479c(u16,u16,u16,u16);
extern void func_ov002_021e2cd4(int,int);
extern int func_ov002_021b9ecc(int,int);
/* This caller passes a player integer; the existing callee C uses void * for that slot. */
extern void func_ov002_021e276c(void *,int,int,int);
extern int func_ov002_021b0c04(int,int);
extern int func_ov002_021e30b4(int,int,int);
extern void func_ov002_02244fe4(int,u32);
#define D(o) (*(int *)(data_ov002_022cd3f4+(o)))
#define S (data_ov002_022d016c.state)
#define IDX(v) ((((u32)(v)<<2)>>24)*2+(((u32)(v)<<18)>>31))
typedef struct { u32 id:13; u32 rest:19; } CardWord;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 top:2; char tail[16]; } Slot;
typedef struct { char header[0x30]; Slot slots[10]; char tail[0x770]; } Player;
extern char data_ov002_022cf16c[];
#define ACTIVE(h,f) (((h)&~(((f)>>6)&1))&~((((f)>>1)|((f)>>2))&1))
int func_ov002_0225c1d8(int player) {
 int other = D(4);
 int opponent, changed, i;

 char *ids, *flags;
 switch (S) {
 case 0:
  func_ov002_0225a578(data_ov002_022cd4e0);
  S++;
 case 1:
  if (func_ov002_021bb068(0x1469)) {
   char *r=data_ov002_022cf16c+(player&1)*0x868+0x30;
   u32 v;
   r=r+D(0x1c)*20;
   v=*(u32 *)r;
   func_ov002_021e276c(player,0x1469,1,(u16)IDX(v));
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
       func_ov002_021df62c(opponent,i,IDX(v));
       func_ov002_021d59cc(player,D(0x1c),(u16)((unsigned char)opponent|((unsigned char)i<<8)),7,zero);
      }
     }
    }
   }
   changed=0;
   if(func_ov002_021b3ecc(opponent,11,0x195f)) {
    if(func_ov002_021bc000(opponent,func_0202eac8)) {
     if(func_ov002_021c1e20(player,D(0x1c),1)==0) {
      func_ov002_021df6d4(opponent,0x195f);
      func_ov002_021d5b80(opponent,11,0x195f,0);
      changed=1;
     }
    }
   }
   if(D(0x18)==0) {
    char *r=(char *)((Player *)data_ov002_022cf16c+((1-player)&1));
    char *p=r+0x30;
    for(i=0;i<=4;i++,r+=20,p+=20) {
     if(func_ov002_021baca8(opponent,i,0x19a8)) {
      if(*(u16 *)(r+0x36)==0) {
       if(!func_ov002_021b3ecc(opponent,i,0xfb6)) {
        u32 v=*(u32 *)p;
        func_ov002_021df62c(opponent,i,IDX(v));
        func_ov002_021d59cc(opponent,i,0xfb6,2,0);
        changed=1;
       }
      }
     }
    }
   }
   if(changed) {
    func_ov002_021d479c((u16)((player?0x8000:0)|0x20),(u16)D(0x1c),0,0);
    return 0;
   }
   S++;
   return 0;
  }
 case 3:
  if(func_ov002_0225a66c()) return 0;
  if(D(0x18)==0) {
   int off;
   u32 f;
   u16 h;
   func_ov002_021e2cd4(1,1);
   off=(player&1)*0x868;
   f=*(u32 *)(data_ov002_022cf1ac+off+D(0x1c)*20);
   h=*(u16 *)(data_ov002_022cf1a4+off+D(0x1c)*20);
   if(ACTIVE(h,f)) {
    int id=func_ov002_021b9ecc(player,D(0x1c));
    switch(id) {
    case 0x18ab: case 0x18ac: case 0x18ad: case 0x1ab9:
     {
      char *r=(char *)data_ov002_022cf16c+off;
      char *p=r+0x30;
      u32 v;
      p=p+D(0x1c)*20;
      v=*(u32 *)p;
      func_ov002_021df62c(player,D(0x1c),IDX(v));
      p=r+0x30;
      p=p+D(0x1c)*20;
      v=*(u32 *)p;
      func_ov002_021e276c(1-player,0x18ab,4,(u16)IDX(v));
     }
     break;
    }
   }
   if(player==*(int *)(data_ov002_022cd73c+4)) func_ov002_021b0c04(12,1);
  }
  {
   int enabled=0;
   int id=func_ov002_021b9ecc(player,D(0x1c));
   switch(id) {
   case 0x158d: if(D(0x18)==0) enabled=1; break;
   case 0x1954: enabled=1; break;
   case 0x1aa0: if(D(0x18)==0) func_ov002_021d59cc(player,D(0x1c),0x1aa0,2,0); break;
   }
   if(enabled) {
    Slot *card=&((Player *)data_ov002_022cf16c)[player&1].slots[D(0x1c)];
    int id=func_ov002_021b9ecc(player,D(0x1c));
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
    int id=func_ov002_021b9ecc(other,D(0x20));
    switch(id) {
    case 0x1a78: enabled=1; break;
    case 0x1aca: if(D(0x18)==0) enabled=1; break;
    }
    if(enabled) {
     Slot *card=(Slot *)(data_ov002_022cf16c+off+0x30+D(0x20)*20);
     int id=func_ov002_021b9ecc(other,D(0x20));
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
  if(func_ov002_0225a66c()) return 0;
  if(*(int *)(data_ov002_022ce288+0x488)==0) return 1;
  func_ov002_02244fe4(19,0);
  *(int *)(data_ov002_022ce288+0x488)=0;
  return 0;
 }
 return 1;
}
