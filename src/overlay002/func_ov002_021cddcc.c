typedef unsigned short u16;
typedef unsigned char u8;
struct Rec { unsigned id:13; unsigned flag13:1; unsigned mid:8; unsigned hi:8; };
typedef struct { unsigned id:13; unsigned owner:1; unsigned f14:1; unsigned f15:2; unsigned f17:1; unsigned f18:1; unsigned f19:1; unsigned f20:1; unsigned f21:1; unsigned hi:8; unsigned rest:2; } Card;
typedef struct { u16 flags, kind, dest, arg; char pad[0x804]; int active,state,pad814; Card card; } State;
typedef struct { u16 player:1; u16 kind:5; u16 extra:8; u16 flag:1; u16 mode:1; } Record;
typedef struct { unsigned flags; char pad[0x864]; } Player;
extern State data_ov002_022ce950;
extern struct Rec data_ov002_022cf168;
extern Player data_ov002_022cf288[];
extern int data_ov002_022cd73c[];
extern unsigned int func_0202b8a8(int id);
extern int func_0202e234(int x);
extern int func_0202e2f8(int unused0);
extern int func_0202effc(int x);
extern int func_ov002_021b0c04(int self,int arg1);
extern void func_ov002_021b1f20(int a0,int a1,int a2,int a3,int a4);
extern int func_ov002_021b9128(int a,int b);
extern void func_ov002_021b91c4(int *dst,const int *src);
extern int func_ov002_021b98c4(int side,int id);
extern int func_ov002_021b993c(int side,int id);
extern int func_ov002_021b9aa8(unsigned int a,unsigned int b);
extern void func_ov002_021baa04(int player,int kind,int extra);
extern void func_ov002_021bab38(int arg0,int kind,int v,struct Rec *p);
extern int func_ov002_021baca8(int a0,int a1,int a2);
extern void func_ov002_021c2934(int player,int arg1,int arg2);
extern void func_ov002_021c29bc(int player,int arg);
extern void *func_ov002_021c93f0(int player,int kind,int extra);
extern int func_ov002_021c9504(int player,int kind,int extra);
extern int func_ov002_021c97f8(int player,int kind,int extra);
extern int func_ov002_021c988c(int player,int kind,int extra);
extern int func_ov002_0229ade0(int a,int b,int c,int d);
extern int func_ov002_0229c7f8(int arg);
void func_ov002_021cddcc(void) {
 int side=(data_ov002_022ce950.flags & 0x8000)?1:0;
 int kind=data_ov002_022ce950.kind;
 int dest=data_ov002_022ce950.dest;
 int is15=(u8)dest==15;
 int slot=(u8)kind;
 int extra=(u8)(kind>>8);
 u8 sub=dest>>8;
 int dk=(u8)dest;
 int clear=dk==13 || dk==12;
 int low=(u8)(sub&15);
 int high=(u8)((sub&0xf0)>>4);
 int arg=data_ov002_022ce950.arg;
 Record a,b;
 switch(slot) {
 case 13: extra=func_ov002_021b98c4(side,arg); break;
 case 12: extra=func_ov002_021b993c(side,arg); break;
 case 11: extra=func_ov002_021b9aa8(side,arg); break;
 }
 switch(data_ov002_022ce950.state) {
 case 0: data_ov002_022ce950.state++; return;
 case 1: {
 Card *q=func_ov002_021c93f0(side,slot,extra);
 int n=((Card *)func_ov002_021c93f0(side,slot,extra))->hi*2+q->owner;
 if(n) func_ov002_0229ade0(0x1d,side,(u16)((u8)slot|((u8)extra<<8)),clear?0:n);
 else data_ov002_022ce950.active=0;
 data_ov002_022ce950.state++;
 return;
 }
 case 2:
 if(func_ov002_0229c7f8(0x1d)) return;
 if(clear) {
 Card *p=func_ov002_021c93f0(side,slot,extra);
 p->f18=0; p->f19=0; p->f17=0; p->f20=0; p->f14=0; p->f21=0;
 func_ov002_021b91c4((int *)&data_ov002_022cf168,(int *)p);
 } else {
 Card *p=func_ov002_021c93f0(side,slot,extra);
 p->f18=low; p->f19=1; p->f17=0; p->f20=0;
 if(high) p->f14=0;
 if(is15) p->f21=0;
 if(dk==14 && !func_0202e2f8(p->id)) {
 if(slot<5 && high==0 && func_0202e234(p->id)) {
 if(side==p->owner) data_ov002_022cf288[side&1].flags|=0x2000000;
 if((int)func_0202b8a8(p->id)>=8) func_ov002_021b1f20(side,11,1,0x165a,0);
 func_ov002_021c2934(0,0x14bf,1<<(p->owner<<3));
 func_ov002_021c2934(1,0x14bf,1<<(p->owner<<3));
 if(func_ov002_021b9128(p->id,4)) func_ov002_021c29bc(side,0x1762);
 if(func_0202effc(p->id)) {
 int i=5;
 for(;i<10;++i) if(func_ov002_021baca8(side,i,0x1972)) func_ov002_021b1f20(side,i,1,0x1972,0);
 }
 }
 func_ov002_021c2934(0,0x1361,1<<(p->owner<<3));
 func_ov002_021c2934(1,0x1361,1<<(p->owner<<3));
 if(func_0202e234(p->id)) func_ov002_021c29bc(1-p->owner,0x1574);
 }
 if(is15 && !func_0202e2f8(p->id)) {
 func_ov002_021c2934(0,0x16da,1);
 func_ov002_021c2934(1,0x16da,1);
 }
 func_ov002_021b91c4((int *)&data_ov002_022cf168,(int *)p);
 }
 if(side==(data_ov002_022cd73c[1]^1) && low) {
 func_ov002_021b0c04(13,1);
 if(slot<=4) func_ov002_021b0c04(14,1);
 if(is15 && !func_0202e2f8(func_ov002_021c9504(side,slot,extra))) {
 func_ov002_021b0c04(0x26,1);
 if(func_0202e234(data_ov002_022ce950.card.id)) func_ov002_021b0c04(0x27,1);
 }
 }
 a.player=(u16)side;
 a.kind=(u16)slot;
 a.extra=(u16)extra;
 a.mode=(u16)func_ov002_021c97f8(side,slot,extra);
 a.flag=(u16)func_ov002_021c988c(side,slot,extra);
 b.player=(u16)data_ov002_022ce950.card.owner;
 b.kind=(u16)dk;
 b.extra=(u16)(dk==13?0:1);
 func_ov002_021baa04(a.player,a.kind,extra);
 func_ov002_021bab38(b.player,b.kind,is15?0:b.extra,&data_ov002_022cf168);
 b.mode=(u16)func_ov002_021c97f8(b.player,b.kind,b.extra);
 b.flag=(u16)func_ov002_021c988c(b.player,b.kind,b.extra);
 func_ov002_0229ade0(0x18,(u16)(data_ov002_022ce950.card.hi*2+data_ov002_022ce950.card.owner)|0x50000,*(u16 *)&a,*(u16 *)&b);
 data_ov002_022ce950.state++;
 return;
 case 3:
 if(low && slot+extra<=10) func_ov002_0229ade0(0x4a,side,data_ov002_022ce950.card.id,0);
 data_ov002_022ce950.state++; return;
 case 4:
 if(func_ov002_0229c7f8(0x4a)==0) data_ov002_022ce950.active=0;
 break;
 }
}
