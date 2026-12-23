typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {u32 player:1; u32 slot:4; u32 active:1; u32 mode:2; u32 id:15; u32 index:9;} Selection;
typedef struct {u32 low:8; u32 middle:8; u32 high:8; u32 rest:8;} Step;
typedef struct {Selection sel; u16 flags; u16 value6; u8 count, distinct; u16 refs[3]; u16 pairs[3]; u16 pad:2; u16 flag:1; u16 rest:13; Step step;} Control;
typedef struct {u32 id:13; u32 bit:1; u32 pad:8; u32 code:8; u32 top:2; char tail[16];} Card;
typedef struct {char pad[48]; Card cards[11]; char tail[1884];} Player;
typedef struct {u32 id:9; u32 player:1; u32 slot:4; u32 flag14:1; u32 flag15:1; u32 flag16:1; u32 flag17:1; u32 type:2; u32 rest:12;} Packet;
typedef union {Packet f; u32 value;} Message;
typedef struct {u16 id:13; u16 rest:3; u16 extra;} Ref;
extern Control data_ov002_022cd300;
extern Step data_ov002_022cd318;
extern int data_ov002_022cd744[];
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1ac[];
extern struct {char pad[0xcec]; int index; char gap[0x54]; int result;} data_ov002_022d016c;
extern Ref data_ov002_022d0250[];
extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b890(int id);
extern int func_0202ef08(int x);
extern void func_ov002_021ae638(int p, unsigned int b, unsigned int c);
extern u32 func_ov002_021b947c(u32 key);
extern int func_ov002_021baca8(int a0,int a1,int a2);
extern int func_ov002_021bad58(int,int);
extern void func_ov002_021c4c9c(int,int,int *);
extern int func_ov002_021c848c(int a,int b);
extern int func_ov002_021c93cc(int a,int b,int bit);
extern void func_ov002_021d479c(u16 a0,u16 a1,u16 a2,u16 a3);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021d90c0(int flag,int arg1,int arg2);
extern void func_ov002_021d93e0(int a,int b,int c);
extern int func_ov002_021deb84(int arg0,int arg1);
extern void func_ov002_021df62c(int arg0,int arg1,int idx);
extern void func_ov002_021df6d4(int arg0,int arg1);
extern int func_ov002_021e30b4(int arg0,int arg1,int arg2);
extern int func_ov002_021fe3d4(void);
extern void func_ov002_0225406c(int a,int b);
extern void func_ov002_02256f38(int card);
extern int func_ov002_022768b4(int a);
extern int func_ov002_022862cc(int a,int b,int c,int d,int arg5,int arg6);
int func_ov002_02276bb8(void) {
 Control *self = &data_ov002_022cd300;
 Packet m;
 int unique[3];
 int buf[11];
 int i,j,n,player,id,pair,other;
 int attack,defense;
 u32 mask;
 Card *p;
 switch(data_ov002_022cd300.step.low) {
 case 0:
 if(self->sel.mode==2) {
 if(data_ov002_022cd744[self->sel.player]==1) {
 data_ov002_022d016c.result=func_ov002_022862cc(self->sel.player,self->sel.id,self->sel.active,self->count,(int)self->pairs,0);
 } else func_ov002_021ae638(0xf7,self->sel.index,self->sel.active);
 }
 data_ov002_022cd318.low++;
 return 0;
 case 1: {
 int i;
 int mask;
 if(self->sel.mode==2) {
 self->sel.mode=data_ov002_022d016c.result;
 if(self->sel.mode==0) self->sel.active=1;
 }
 if(self->sel.active) func_ov002_021d479c((self->sel.player?0x8000:0)|0x60,self->sel.id,self->sel.mode,self->count);
 mask=0;
 self->distinct=0;
 for(i=0;i<self->count;i++) {
 pair=self->pairs[i];
 func_ov002_021d479c(((pair&0xff)?0x8000:0)|0x4a,(u8)(pair>>8),0,0);
 if(i==0 || self->pairs[i]!=self->pairs[i-1]) self->distinct++;
 }
 for(i=0;i<self->count;i++) {
 u16 v=self->pairs[i];
 int slot=v>>8;
 int lo=v;
 mask|=1<<((u8)slot+((u8)lo<<4));
 if(i>0 && self->pairs[i]==self->pairs[i-1]) {
 func_ov002_021df6d4(self->sel.player,((Player *)data_ov002_022cf16c)[(u8)self->pairs[i]&1].cards[(u8)(self->pairs[i]>>8)].id);
 }
 }
 func_ov002_021deb84(self->sel.player,mask);
 func_ov002_021d479c((self->sel.player?0x8000:0)|0x4f,self->sel.id,(self->sel.player&1)|((self->sel.slot&31)<<1)|((self->sel.active&1)<<14)|((self->sel.mode&1)<<15),self->sel.index*2+self->flag);
 n=0;
 for(i=0;i<self->count;i++) {
 if(i==0 || self->pairs[i]!=self->pairs[i-1]) unique[n++]=self->pairs[i];
 }
 switch(self->sel.id) {
 case 0x1388:
 if(self->sel.active && n==3) {
 int i,defense,attack;
 attack=0; defense=0;
 for(i=0;i<n;i++) {
 pair=unique[i];
 func_ov002_021c4c9c((u8)pair,(u8)((u16)pair>>8),buf);
 attack+=buf[7]; defense+=buf[8];
 }
 if(defense>0xffff) defense=0xffff;
 if(attack>0xffff) attack=0xffff;
 func_ov002_021d90c0(self->sel.player,self->sel.slot,(u16)attack|((u16)defense<<16));
 }
 break;
 case 0x164f:
 if(n>=1) {
 pair=unique[0];
 p=&((Player *)data_ov002_022cf16c)[(u8)pair&1].cards[(u8)((u16)pair>>8)];
 func_ov002_021d59cc(self->sel.player,self->sel.slot,(u16)self->sel.id,5,(u16)(p->code*2+p->bit));
 }
 break;
 case 0x1654:
 if(self->sel.active && n==2) {
 pair=unique[0]; other=unique[1];
 attack=func_ov002_021c848c((u8)pair,(u8)((u16)pair>>8));
 defense=func_ov002_021c848c((u8)other,(u8)((u16)other>>8));
 func_ov002_021d90c0(self->sel.player,self->sel.slot,attack+defense);
 }
 break;
 case 0x1688:
 if(self->sel.active && n==1) {
 pair=unique[0]; attack=func_ov002_021c848c((u8)pair,(u8)((u16)pair>>8));
 func_ov002_021d90c0(self->sel.player,self->sel.slot,attack*2);
 }
 break;
 case 0x1838: case 0x1864:
 if(self->value6) func_ov002_021d90c0(self->sel.player,self->sel.slot,1);
 break;
 case 0x1a1d:
 if(self->count && func_0202ef08(data_ov002_022d0250[self->refs[0]].id)) func_ov002_021d90c0(self->sel.player,self->sel.slot,data_ov002_022d0250[self->refs[0]].id*10);
 break;
 case 0x1a20:
 if(self->count==0) func_ov002_021d59cc(self->sel.player,self->sel.slot,(u16)self->sel.id,5,0);
 break;
 case 0x1a21:
 if(n==1) func_ov002_021d59cc(self->sel.player,self->sel.slot,(u16)self->sel.id,5,0);
 break;
 case 0x1a30:
 if(self->count) {
 pair=self->pairs[0];
 if(func_ov002_021c93cc((u8)pair,(u8)(pair>>8),func_0202b890(self->sel.id))) func_ov002_021d90c0(self->sel.player,self->sel.slot,1);
 }
 break;
 }
 data_ov002_022cd318.low++;
 return 0;
 }
 case 2:
 if(!self->sel.active) {data_ov002_022cd300.step.low=9; return 0;}
 func_ov002_021d479c((self->sel.player?0x8000:0)|0x2c,self->sel.id,self->sel.slot,0);
 data_ov002_022cd300.step.low=3;
 return 0;
 case 3: case 4: case 5: case 6: case 7:
 return func_ov002_022768b4(0x1f);
 case 8:
 if(((Player *)data_ov002_022cf16c)[self->sel.player&1].cards[self->sel.slot].id==0) return 1;
 func_ov002_021d479c((self->sel.player?0x8000:0)|0x45,self->sel.slot,data_ov002_022cd300.flags,self->count);
 data_ov002_022cd318.low++;
 return 0;
 case 9: {
 int i,n;
 if(func_ov002_021fe3d4()) return 0;
 for(i=0;i<self->count;i++) {
 int id=data_ov002_022d0250[self->refs[i]].id;
 switch(id) {
 case 0x14ba:
 if((self->pairs[i]&0xff)!=self->sel.player) break;
 if(func_0202b878(self->sel.id)!=func_0202b878(id)) break;
 case 0x14f3: {
 int player,j;
 int pair=self->refs[i];
 j=func_ov002_021b947c(pair);
 player=pair&1;
 func_ov002_021e30b4((((u32)player<<31)&0x80000000)|(((u32)(self->sel.player!=player)<<24)&0x1000000)|0x400000|(((u32)(u8)((u16)j>>8)<<16)&0x1f0000)|(u16)id,self->refs[i],0);
 break;
 }
 }
 }
 n=0;
 for(i=0;i<self->count;i++) if(i==0 || self->pairs[i]!=self->pairs[i-1]) n++;
 if(n>=2) {
 for(i=5;i<10;i++) {
 if(func_ov002_021baca8(self->sel.player,i,0x1662)) {
 player=self->sel.player;
 p=&((Player *)data_ov002_022cf16c)[player&1].cards[i];
 func_ov002_021e30b4((((u32)player<<31)&0x80000000)|0x200000|(((u32)i<<16)&0x1f0000)|0x1662,(u16)(p->code*2+p->bit),0);
 }
 }
 }
 {int player,j,i;
 for(i=0;i<2;i++) {
 player=data_ov002_022d016c.index^i;
 for(j=5;j<=9;j++) if(func_ov002_021baca8(player,j,0x19b2)) func_ov002_021d93e0(player,j,1);
 }
 }
 if(self->sel.active) {
 func_ov002_0225406c(self->sel.player,self->sel.slot);
 func_ov002_02256f38(self->sel.id);
 if(func_ov002_021bad58(self->sel.player,self->sel.slot)) {
 m.player=self->sel.player;
 m.slot=self->sel.slot;
 m.flag15=1;
 m.flag14=self->sel.mode;
 p=&((Player *)data_ov002_022cf16c)[self->sel.player&1].cards[self->sel.slot];
 m.id=p->code*2+p->bit;
 m.flag16=0;
 m.flag17=(data_ov002_022cd300.flags&1)>0;
 m.type=self->distinct;
 switch(self->sel.id) {
 case 0x13b5: case 0x154b:
 if(self->count<3) break;
 case 0x156a: case 0x158b: case 0x172d: case 0x1737: case 0x174d: case 0x17e2:
 case 0x182e: case 0x185f: case 0x1864: case 0x18e0: case 0x1918: case 0x1a1d: case 0x1a0a: case 0x1a30:
 if(!self->count) break;
 case 0x119a: case 0x120e: case 0x128a: case 0x128e: case 0x1293: case 0x12b4: case 0x1334: case 0x1341:
 case 0x14ac: case 0x14c6: case 0x14cc: case 0x14fd: case 0x1503: case 0x1526: case 0x158e: case 0x15b6:
 case 0x15d0: case 0x15d4: case 0x1617: case 0x164a: case 0x1694: case 0x16f8: case 0x16fd:
 case 0x170c: case 0x17ee: case 0x1807: case 0x180b: case 0x180c: case 0x189e: case 0x1900: case 0x1938: case 0x1996: case 0x19c0: case 0x19c6: case 0x19d3: case 0x1a80: case 0x1aae: case 0x1aaf: case 0x1ab0: case 0x1b1a:
 func_ov002_021e30b4(((self->sel.player<<31)&0x80000000)|0xc200000|(((u32)self->sel.slot<<16)&0x1f0000)|(u16)self->sel.id,(u16)m.id,*(u32 *)&m);
 break;
 }
 }
 player=self->sel.player;
 j=self->sel.slot;
 pair=*(u16 *)(data_ov002_022cf1a4+(player&1)*0x868+j*20);
 mask=*(u32 *)(data_ov002_022cf1ac+(player&1)*0x868+j*20);
 if((pair&~((mask>>6)&1))&~(((mask>>1)|(mask>>2))&1)) {
 switch(self->sel.id) {
 case 0x1837: case 0x1913: case 0x1962:
 func_ov002_021df62c(player,j,self->sel.index);
 func_ov002_021d93e0(self->sel.player,self->sel.slot,3);
 break;
 case 0x19bf:
 func_ov002_021df62c(player,j,self->sel.index);
 func_ov002_021d93e0(self->sel.player,self->sel.slot,2);
 break;
 }
 }
 }
 data_ov002_022cd318.low++;
 return 0;
 }
 }
 return 1;
}
