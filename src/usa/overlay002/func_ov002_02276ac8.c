#include "../game/ov002_selection.h"

typedef struct {u32 low:8; u32 middle:8; u32 high:8; u32 rest:8;} Step;
typedef struct {u32 id:13; u32 bit:1; u32 pad:8; u32 code:8; u32 top:2; char tail[16];} Card;
typedef struct {char pad[48]; Card cards[11]; char tail[1884];} Player;
typedef struct {u32 id:9; u32 player:1; u32 slot:4; u32 flag14:1; u32 flag15:1; u32 flag16:1; u32 flag17:1; u32 type:2; u32 rest:12;} Packet;
typedef union {Packet f; u32 value;} Message;
typedef struct {u16 id:13; u16 rest:3; u16 extra;} Ref;
extern Step data_ov002_022cd238;
extern int data_ov002_022cd664[];
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern struct {char pad[0xcec]; int index; char gap[0x54]; int result;} data_ov002_022d008c;
extern Ref data_ov002_022d0170[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern int func_0202eeb4(int x);
extern void func_ov002_021ae558(int p, unsigned int b, unsigned int c);
extern u32 func_ov002_021b939c(u32 key);
extern int func_ov002_021babc8(int a0,int a1,int a2);
extern int func_ov002_021bac78(int,int);
extern void func_ov002_021c4bbc(int,int,int *);
extern int func_ov002_021c83ac(int a,int b);
extern int func_ov002_021c92ec(int a,int b,int bit);
extern void func_ov002_021d46ac(u16 a0,u16 a1,u16 a2,u16 a3);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021d8fd0(int flag,int arg1,int arg2);
extern void func_ov002_021d92f0(int a,int b,int c);
extern int func_ov002_021dea94(int arg0,int arg1);
extern void func_ov002_021df53c(int arg0,int arg1,int idx);
extern void func_ov002_021df5e4(int arg0,int arg1);
extern int func_ov002_021e2fc4(int arg0,int arg1,int arg2);
extern int func_ov002_021fe2e4(void);
extern void func_ov002_02253f84(int a,int b);
extern void func_ov002_02256e50(int card);
extern int func_ov002_022767c4(int a);
extern int func_ov002_022861bc(int a,int b,int c,int d,int arg5,int arg6);
int func_ov002_02276ac8(void) {
 Ov002Selection *self = &data_ov002_022cd220;
 Packet m;
 int unique[3];
 int buf[11];
 int i,j,n,player,id,pair,other;
 int attack,defense;
 u32 mask;
 Card *p;
 switch(data_ov002_022cd220.phase) {
 case 0:
 if(self->mode==2) {
 if(data_ov002_022cd664[self->player]==1) {
 data_ov002_022d008c.result=func_ov002_022861bc(self->player,self->card,self->active,self->count,(int)self->list,0);
 } else func_ov002_021ae558(0xf7,self->index,self->active);
 }
 data_ov002_022cd238.low++;
 return 0;
 case 1: {
 int i;
 int mask;
 if(self->mode==2) {
 self->mode=data_ov002_022d008c.result;
 if(self->mode==0) self->active=1;
 }
 if(self->active) func_ov002_021d46ac((self->player?0x8000:0)|0x60,self->card,self->mode,self->count);
 mask=0;
 self->distinct=0;
 for(i=0;i<self->count;i++) {
 pair=self->list[i];
 func_ov002_021d46ac(((pair&0xff)?0x8000:0)|0x4a,(u8)(pair>>8),0,0);
 if(i==0 || self->list[i]!=self->list[i-1]) self->distinct++;
 }
 for(i=0;i<self->count;i++) {
 u16 v=self->list[i];
 int slot=v>>8;
 int lo=v;
 mask|=1<<((u8)slot+((u8)lo<<4));
 if(i>0 && self->list[i]==self->list[i-1]) {
 func_ov002_021df5e4(self->player,((Player *)data_ov002_022cf08c)[(u8)self->list[i]&1].cards[(u8)(self->list[i]>>8)].id);
 }
 }
 func_ov002_021dea94(self->player,mask);
 func_ov002_021d46ac((self->player?0x8000:0)|0x4f,self->card,(self->player&1)|((self->slot&31)<<1)|((self->active&1)<<14)|((self->mode&1)<<15),self->index*2+self->flag2);
 n=0;
 for(i=0;i<self->count;i++) {
 if(i==0 || self->list[i]!=self->list[i-1]) unique[n++]=self->list[i];
 }
 switch(self->card) {
 case 0x1388:
 if(self->active && n==3) {
 int i,defense,attack;
 attack=0; defense=0;
 for(i=0;i<n;i++) {
 pair=unique[i];
 func_ov002_021c4bbc((u8)pair,(u8)((u16)pair>>8),buf);
 attack+=buf[7]; defense+=buf[8];
 }
 if(defense>0xffff) defense=0xffff;
 if(attack>0xffff) attack=0xffff;
 func_ov002_021d8fd0(self->player,self->slot,(u16)attack|((u16)defense<<16));
 }
 break;
 case 0x164f:
 if(n>=1) {
 pair=unique[0];
 p=&((Player *)data_ov002_022cf08c)[(u8)pair&1].cards[(u8)((u16)pair>>8)];
 func_ov002_021d58dc(self->player,self->slot,(u16)self->card,5,(u16)(p->code*2+p->bit));
 }
 break;
 case 0x1654:
 if(self->active && n==2) {
 pair=unique[0]; other=unique[1];
 attack=func_ov002_021c83ac((u8)pair,(u8)((u16)pair>>8));
 defense=func_ov002_021c83ac((u8)other,(u8)((u16)other>>8));
 func_ov002_021d8fd0(self->player,self->slot,attack+defense);
 }
 break;
 case 0x1688:
 if(self->active && n==1) {
 pair=unique[0]; attack=func_ov002_021c83ac((u8)pair,(u8)((u16)pair>>8));
 func_ov002_021d8fd0(self->player,self->slot,attack*2);
 }
 break;
 case 0x1838: case 0x1864:
 if(self->savedCard) func_ov002_021d8fd0(self->player,self->slot,1);
 break;
 case 0x1a1d:
 if(self->count && func_0202eeb4(data_ov002_022d0170[self->refs[0]].id)) func_ov002_021d8fd0(self->player,self->slot,data_ov002_022d0170[self->refs[0]].id*10);
 break;
 case 0x1a20:
 if(self->count==0) func_ov002_021d58dc(self->player,self->slot,(u16)self->card,5,0);
 break;
 case 0x1a21:
 if(n==1) func_ov002_021d58dc(self->player,self->slot,(u16)self->card,5,0);
 break;
 case 0x1a30:
 if(self->count) {
 pair=self->list[0];
 if(func_ov002_021c92ec((u8)pair,(u8)(pair>>8),func_0202b83c(self->card))) func_ov002_021d8fd0(self->player,self->slot,1);
 }
 break;
 }
 data_ov002_022cd238.low++;
 return 0;
 }
 case 2:
 if(!self->active) {data_ov002_022cd220.phase=9; return 0;}
 func_ov002_021d46ac((self->player?0x8000:0)|0x2c,self->card,self->slot,0);
 data_ov002_022cd220.phase=3;
 return 0;
 case 3: case 4: case 5: case 6: case 7:
 return func_ov002_022767c4(0x1f);
 case 8:
 if(((Player *)data_ov002_022cf08c)[self->player&1].cards[self->slot].id==0) return 1;
 func_ov002_021d46ac((self->player?0x8000:0)|0x45,self->slot,data_ov002_022cd220.flags,self->count);
 data_ov002_022cd238.low++;
 return 0;
 case 9: {
 int i,n;
 if(func_ov002_021fe2e4()) return 0;
 for(i=0;i<self->count;i++) {
 int id=data_ov002_022d0170[self->refs[i]].id;
 switch(id) {
 case 0x14ba:
 if((self->list[i]&0xff)!=self->player) break;
 if(func_0202b824(self->card)!=func_0202b824(id)) break;
 case 0x14f3: {
 int player,j;
 int pair=self->refs[i];
 j=func_ov002_021b939c(pair);
 player=pair&1;
 func_ov002_021e2fc4((((u32)player<<31)&0x80000000)|(((u32)(self->player!=player)<<24)&0x1000000)|0x400000|(((u32)(u8)((u16)j>>8)<<16)&0x1f0000)|(u16)id,self->refs[i],0);
 break;
 }
 }
 }
 n=0;
 for(i=0;i<self->count;i++) if(i==0 || self->list[i]!=self->list[i-1]) n++;
 if(n>=2) {
 for(i=5;i<10;i++) {
 if(func_ov002_021babc8(self->player,i,0x1662)) {
 player=self->player;
 p=&((Player *)data_ov002_022cf08c)[player&1].cards[i];
 func_ov002_021e2fc4((((u32)player<<31)&0x80000000)|0x200000|(((u32)i<<16)&0x1f0000)|0x1662,(u16)(p->code*2+p->bit),0);
 }
 }
 }
 {int player,j,i;
 for(i=0;i<2;i++) {
 player=data_ov002_022d008c.index^i;
 for(j=5;j<=9;j++) if(func_ov002_021babc8(player,j,0x19b2)) func_ov002_021d92f0(player,j,1);
 }
 }
 if(self->active) {
 func_ov002_02253f84(self->player,self->slot);
 func_ov002_02256e50(self->card);
 if(func_ov002_021bac78(self->player,self->slot)) {
 m.player=self->player;
 m.slot=self->slot;
 m.flag15=1;
 m.flag14=self->mode;
 p=&((Player *)data_ov002_022cf08c)[self->player&1].cards[self->slot];
 m.id=p->code*2+p->bit;
 m.flag16=0;
 m.flag17=(data_ov002_022cd220.flags&1)>0;
 m.type=self->distinct;
 switch(self->card) {
 case 0x13b5: case 0x154b:
 if(self->count<3) break;
 case 0x156a: case 0x158b: case 0x172d: case 0x1737: case 0x174d: case 0x17e2:
 case 0x182e: case 0x185f: case 0x1864: case 0x18e0: case 0x1918: case 0x1a1d: case 0x1a0a: case 0x1a30:
 if(!self->count) break;
 case 0x119a: case 0x120e: case 0x128a: case 0x128e: case 0x1293: case 0x12b4: case 0x1334: case 0x1341:
 case 0x14ac: case 0x14c6: case 0x14cc: case 0x14fd: case 0x1503: case 0x1526: case 0x158e: case 0x15b6:
 case 0x15d0: case 0x15d4: case 0x1617: case 0x164a: case 0x1694: case 0x16f8: case 0x16fd:
 case 0x170c: case 0x17ee: case 0x1807: case 0x180b: case 0x180c: case 0x189e: case 0x1900: case 0x1938: case 0x1996: case 0x19c0: case 0x19c6: case 0x19d3: case 0x1a80: case 0x1aae: case 0x1aaf: case 0x1ab0: case 0x1b1a:
 func_ov002_021e2fc4(((self->player<<31)&0x80000000)|0xc200000|(((u32)self->slot<<16)&0x1f0000)|(u16)self->card,(u16)m.id,*(u32 *)&m);
 break;
 }
 }
 player=self->player;
 j=self->slot;
 pair=*(u16 *)(data_ov002_022cf0c4+(player&1)*0x868+j*20);
 mask=*(u32 *)(data_ov002_022cf0cc+(player&1)*0x868+j*20);
 if((pair&~((mask>>6)&1))&~(((mask>>1)|(mask>>2))&1)) {
 switch(self->card) {
 case 0x1837: case 0x1913: case 0x1962:
 func_ov002_021df53c(player,j,self->index);
 func_ov002_021d92f0(self->player,self->slot,3);
 break;
 case 0x19bf:
 func_ov002_021df53c(player,j,self->index);
 func_ov002_021d92f0(self->player,self->slot,2);
 break;
 }
 }
 }
 data_ov002_022cd238.low++;
 return 0;
 }
 }
 return 1;
}
