typedef unsigned int u32;
typedef struct {
 char p0[0x230]; int x,y,ox,oy;
 unsigned cur:3, prev:3, rest:26;
 int p244[5];
 unsigned p258:10; unsigned cur258:8, prev258:8; unsigned tail258:6;
 int p25c,p260,mode;
 unsigned p268:5; unsigned a268:4; unsigned gap268:4; unsigned b268:4; unsigned tail268:15;
 unsigned low26c:16, high26c:16;
 unsigned cur270:8,prev270:8; unsigned bit270:1,tail270:15;
 int p274;
 unsigned p278:4,bit278:1,tail278:27;
 int p27c;
 unsigned selected:8; unsigned changed:1,clear:1,inhibit:1,tail280:21;
 unsigned p284:28,bit284:1,tail284:3;
 int p288[4]; int handle;
} State;
typedef struct { char p[0x238]; int x,y; char p240[0x7c]; unsigned flags; } Main;
extern State data_ov011_021d403c;
extern char data_ov011_021d4000[];
extern int data_ov011_021d38a8[],data_ov011_021d38f0[][10];
extern void func_02006110(int *,int *);
extern int func_02006c0c(int,int,int);
/* The existing void forwarder discards a classifier result that this caller uses. */
extern int func_020139b4(void);
extern int func_02037208(int,int,int,int);
extern void func_ov000_021ab62c(int,int,int),func_ov000_021ab5d8(int,int,int),func_ov000_021ab688(int,int,int);
extern void func_ov000_021ab8f8(void),func_ov000_021ab4ec(int,int),func_ov000_021af4d8(int,int,int);
extern int func_ov011_021ca400(int,int);
extern int func_ov011_021d1d18(void),func_ov011_021cf2dc(void);
extern int func_ov000_021b142c(void);
extern void func_ov000_021adb9c(void);
extern int func_ov011_021cacec(int);
extern void func_ov011_021c9e98(int),func_ov011_021cad00(int),func_ov011_021cf048(void),func_ov011_021cd754(int),func_ov011_021ca9e8(void);
void func_ov011_021cada4(int arg) {
 int x,y; unsigned flag; State *s=&data_ov011_021d403c; int v=0;
 func_02006110(&x,&y);
 flag=(*(unsigned *)(data_ov011_021d4000+0x2bc));
 x+=(*(int *)(data_ov011_021d4000+0x238))>>12;
 y+=(*(int *)(data_ov011_021d4000+0x23c))>>12;

 if((flag<<22)>>31) {
  switch(s->mode) {case 0:v=s->a268;break;case 1:v=s->b268;break;}
 } else if(arg) {
  x=s->x>>12;y=s->y>>12;
  v=func_ov011_021ca400(x,y)&15;
  switch(s->mode) {case 0:s->a268=v;break;case 1:s->b268=v;break;}
 } else if(func_ov011_021d1d18()==0 && func_ov011_021cf2dc()!=0 && !s->bit278) {
  v=func_ov011_021ca400(x,y)&15;
  if(v) { switch(s->mode) {case 0:s->a268=v;break;case 1:s->b268=v;break;} }
 }
 s->clear=0;
 if(!v)return;
 if(s->changed)return;
 if(v==s->selected && s->prev270==s->cur270 && s->cur==s->prev && s->prev258==s->cur258)return;
 if(s->selected!=v) {
  s->selected=v;s->changed=1;
  func_ov000_021ab62c(0,63,63);
  func_ov000_021ab5d8(0,9,2);
  func_ov000_021ab688(0,0,16);
  func_ov000_021ab8f8();
  func_ov000_021ab4ec(0,9);
  s->low26c=0;
  if(!arg && s->mode==0 && func_ov000_021b142c()!=0 && !s->bit284)func_02037208(56,-1,0,1);
 }
 if(v) {
  switch(s->mode) {
  case 0:
   *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e & 0x43)|4|0x5800;
   s->handle=func_02006c0c(data_ov011_021d38a8[v-1],4,0);
   *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e & ~3)|2;
   break;
  case 1:
   *(volatile unsigned short *)0x04000008=(*(volatile unsigned short *)0x04000008 & 0x43)|4|0xf800;
   s->handle=func_02006c0c(data_ov011_021d38f0[s->a268][v-1],4,0);
   break;
  }
  if(s->bit270) {s->bit270=0;func_ov000_021adb9c();}
  switch(s->mode) {
  case 1:func_ov011_021cacec(0);func_ov011_021c9e98(1);func_ov011_021cad00(s->cur258);break;
  case 0:func_ov000_021af4d8(0,66,func_020139b4());func_ov011_021cf048();func_ov011_021cd754(s->a268);func_ov011_021c9e98(0);break;
  }
  s->prev270=s->cur270;s->prev=s->cur;s->prev258=s->cur258;
 }
 if(func_ov011_021cf2dc())func_ov011_021ca9e8();
}










