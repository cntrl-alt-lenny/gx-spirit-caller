typedef unsigned short u16;
typedef unsigned int u32;
struct Bits { u16 player:1; u16 index:5; u16 rest:10; };
struct Self { u16 id; struct Bits bits; u16 pad4:6; u16 field4:9; u16 top4:1; u16 p6,p8,pa,choice,result; };
struct Func022059d8Self;
struct F021f4a4c_Self;
struct Func021f49d0Self;
typedef struct { char _pad[6]; unsigned short field6:8; unsigned short pad6h:8; } S021b8ecc;
struct Control { char pad[0x5b4]; int state; };
extern struct Control data_ov002_022ce1a8;
struct Entry { u32 id:13; u32 flag:1; u32 pad:8; u32 index:8; u32 rest:2; char unused[16]; };
struct Player { char pad[0x30]; struct Entry slots[100]; char tail[104]; };
extern char data_ov002_022d008c[], data_ov002_022cf09c[], data_ov002_022cf098[];
extern struct Player data_ov002_022cf08c[];
extern int data_ov002_022cd664[];
extern int func_ov002_022576f4(void *);
extern int func_ov002_021bcca0(int,int);
extern int func_ov002_022058e8(struct Func022059d8Self *,int);
extern int func_ov002_021baf88(int);
extern int func_ov002_021b3dec(int,int,int);
extern int func_ov002_021b8dec(S021b8ecc *);
extern int func_ov002_021ff080(int,int,int,int,int);
extern int func_ov002_021bcf50(int);
extern int func_ov002_021ca1d8(int);
extern int func_ov002_021bc538(int);
extern int func_ov002_021c2e44(int,int);
extern int func_ov002_021bad9c(int,int,int);
extern int func_ov002_022579d0(int,int);
extern int func_ov002_021f4170(int,int);
extern int func_ov002_021ae434(int,int,int,int,int,u32);
extern void func_ov002_0226afe0(int,int,int);
extern void func_ov002_0226af00(int arg0, unsigned short arg1, int arg2);
/* As in 021f62ac and 021f83d8, the caller passes arg1 in r1.
 * The current C definition omits that unused second parameter. */
extern int func_ov002_021f48e0(struct Func021f49d0Self *, int);
extern int func_ov002_021f495c(struct F021f4a4c_Self *,int);
extern int func_ov002_021b3538(int,int);
extern void func_ov002_021dea38(int,int);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_0226adb8(int,int,int,int);
#define STATE (data_ov002_022ce1a8.state)
#define MODE (*(int *)(data_ov002_022d008c+0xcf8))
#define SELECT (*(int *)(data_ov002_022d008c+0xd44))
#define COUNT(p) (*(u32 *)(data_ov002_022cf09c+((p)&1)*0x868))
int func_ov002_021f5734(struct Self *self,S021b8ecc *arg1) {
 int message=0x103;
 int flags=0;
 switch (STATE) {
 case 0:
  switch (self->id) {
  case 0x1298:
   self->choice=2; flags=1;
   if(func_ov002_022576f4(self)) flags|=2;
   break;
  case 0x14e0:
   flags=1;
   if(func_ov002_022576f4(self)) flags|=2;
   break;
  case 0x1581:
   self->choice=2; flags=1;
   if(func_ov002_022576f4(self)) {
    if(func_ov002_021bcca0(self->bits.player,-1)) flags|=2;
   }
   break;
  case 0x1599:
   if(COUNT(self->bits.player)) flags|=1;
   if(COUNT(1-self->bits.player)) flags|=2;
   message=0x117;
   break;
  case 0x15cf:
   if(func_ov002_022058e8((struct Func022059d8Self *)self,(int)arg1)) flags|=1;
   if(MODE==2) { if(func_ov002_021baf88(0x13f2)==0) flags|=2; }
   break;
  case 0x15d3: case 0x1916:
   if(func_ov002_022058e8((struct Func022059d8Self *)self,(int)arg1)) flags|=1;
   if(func_ov002_021b3dec(self->bits.player,self->bits.index,0x15d3)==0) flags|=2;
   break;
  case 0x15e7: case 0x1885: flags=3; break;
  case 0x15f1:
   if(func_ov002_021b8dec(arg1)) flags|=1;
   if(func_ov002_021ff080(self->bits.player,1,self->field4,0,1)) flags|=2;
   break;
  case 0x15f7:
   self->choice=1;
   if(func_ov002_021bcf50(self->bits.player)>=0) {
    if(func_ov002_022576f4(self)) flags|=1;
   }
   self->choice=2;
   if(func_ov002_021ca1d8(self->bits.player)) {
    if(func_ov002_021bc538(self->bits.player)) {
     if(func_ov002_022576f4(self)) flags|=2;
    }
   }
   break;
  case 0x1679:
   if(func_ov002_021c2e44(self->bits.player,0x167a)) flags|=1;
   if(func_ov002_021c2e44(self->bits.player,0x167b)) flags|=2;
   break;
  case 0x1776:
   flags=1;
   if(func_ov002_022576f4(self)) { if(COUNT(self->bits.player)>=2) flags|=2; }
   break;
  case 0x1841: {
   int player=self->bits.player;
   if(COUNT(player)) {
    if(MODE==0 || func_ov002_021bad9c(1-player,0x178b,-1)==0) flags|=1;
   }
   if(*(u32 *)(data_ov002_022cf098+((1-self->bits.player)&1)*0x868)) flags|=2;
   break;
  }
  }
  if(flags==0) return -1;
  if(data_ov002_022cd664[self->bits.player]==1) {
   switch(self->id) {
   case 0x1298:
    if(func_ov002_022579d0((int)self,1-self->bits.player)) SELECT=1;
    else SELECT=0;
    break;
   case 0x14e0:
    if((flags&2) && func_ov002_022579d0((int)self,1-self->bits.player)) SELECT=1;
    else SELECT=0;
    break;
   case 0x1599: case 0x1679: case 0x1776:
    if(flags&2) SELECT=1;
    else SELECT=0;
    break;
   default:
    if(flags&1) SELECT=0;
    else SELECT=1;
    break;
   }
  } else {
   int first=func_ov002_021f4170(self->id,0);
   int second=func_ov002_021f4170(self->id,1);
   func_ov002_021ae434(message,first,second,0,0,flags);
  }
  STATE++;
  return 0;
 case 1:
  self->choice=SELECT+1;
  func_ov002_0226afe0(1-self->bits.player,self->id,SELECT);
  STATE++;
  return flags;
 case 2:
  switch(self->id) {
  case 0x1581:
   if(self->choice==2) func_ov002_0226af00(self->bits.player,0xffff,1);
   break;
  case 0x1599:
   func_ov002_021f48e0((struct Func021f49d0Self *)self,(int)arg1);
   func_ov002_021f495c((struct F021f4a4c_Self *)self,(int)arg1);
   break;
  case 0x15cf:
   if(self->choice==1) func_ov002_021f495c((struct F021f4a4c_Self *)self,(int)arg1);
   if(self->choice==2) {
    int key=func_ov002_021b3538(self->bits.player,self->bits.index);
    struct Entry *entry;
    func_ov002_021dea38(self->bits.player,self->bits.index);
    entry=&data_ov002_022cf08c[(unsigned char)key&1].slots[(short)(unsigned char)((u16)key>>8)];
    self->result=entry->index*2+entry->flag;
   }
   break;
  case 0x15d3: case 0x1916:
   if(self->choice==1) func_ov002_021f495c((struct F021f4a4c_Self *)self,(int)arg1);
   if(self->choice==2) func_ov002_021d58dc(self->bits.player,self->bits.index,0x15d3,2,0);
   break;
  case 0x15f1:
   if(self->choice==2) func_ov002_0226adb8(self->bits.player,1,0,1);
   break;
  case 0x1679:
   func_ov002_021f48e0((struct Func021f49d0Self *)self,(int)arg1);
   break;
  }
  return 1;
 }
 return flags;
}
