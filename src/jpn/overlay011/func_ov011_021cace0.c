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
extern State data_ov011_021d3f5c;
extern char data_ov011_021d3f20[];
extern int data_ov011_021d37c8[],data_ov011_021d3810[][10];
extern void func_020060f4(int *,int *);
extern int func_02006bf0(int,int,int);
/* The existing void forwarder discards a classifier result that this caller uses. */
extern int func_02013980(void);
extern int func_020371b8(int,int,int,int);
extern void func_ov000_021ab54c(int,int,int),func_ov000_021ab4f8(int,int,int),func_ov000_021ab5a8(int,int,int);
extern void func_ov000_021ab818(void),func_ov000_021ab40c(int,int),func_ov000_021af3ec(int,int,int);
extern int func_ov011_021ca320(int,int);
extern int func_ov011_021d1c28(void),func_ov011_021cf218(void);
extern int func_ov000_021b1340(void);
extern void func_ov000_021adabc(void);
extern int func_ov011_021cac28(int);
extern void func_ov011_021c9db8(int),func_ov011_021cac3c(int),func_ov011_021cef84(void),func_ov011_021cd690(int),func_ov011_021ca908(void);
void func_ov011_021cace0(int arg) {
 int x,y; unsigned flag; State *s=&data_ov011_021d3f5c; int v=0;
 func_020060f4(&x,&y);
 flag=(*(unsigned *)(data_ov011_021d3f20+0x2bc));
 x+=(*(int *)(data_ov011_021d3f20+0x238))>>12;
 y+=(*(int *)(data_ov011_021d3f20+0x23c))>>12;

 if((flag<<22)>>31) {
  switch(s->mode) {case 0:v=s->a268;break;case 1:v=s->b268;break;}
 } else if(arg) {
  x=s->x>>12;y=s->y>>12;
  v=func_ov011_021ca320(x,y)&15;
  switch(s->mode) {case 0:s->a268=v;break;case 1:s->b268=v;break;}
 } else if(func_ov011_021d1c28()==0 && func_ov011_021cf218()!=0 && !s->bit278) {
  v=func_ov011_021ca320(x,y)&15;
  if(v) { switch(s->mode) {case 0:s->a268=v;break;case 1:s->b268=v;break;} }
 }
 s->clear=0;
 if(!v)return;
 if(s->changed)return;
 if(v==s->selected && s->prev270==s->cur270 && s->cur==s->prev && s->prev258==s->cur258)return;
 if(s->selected!=v) {
  s->selected=v;s->changed=1;
  func_ov000_021ab54c(0,63,63);
  func_ov000_021ab4f8(0,9,2);
  func_ov000_021ab5a8(0,0,16);
  func_ov000_021ab818();
  func_ov000_021ab40c(0,9);
  s->low26c=0;
  if(!arg && s->mode==0 && func_ov000_021b1340()!=0 && !s->bit284)func_020371b8(56,-1,0,1);
 }
 if(v) {
  switch(s->mode) {
  case 0:
   *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e & 0x43)|4|0x5800;
   s->handle=func_02006bf0(data_ov011_021d37c8[v-1],4,0);
   *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e & ~3)|2;
   break;
  case 1:
   *(volatile unsigned short *)0x04000008=(*(volatile unsigned short *)0x04000008 & 0x43)|4|0xf800;
   s->handle=func_02006bf0(data_ov011_021d3810[s->a268][v-1],4,0);
   break;
  }
  if(s->bit270) {s->bit270=0;func_ov000_021adabc();}
  switch(s->mode) {
  case 1:func_ov011_021cac28(0);func_ov011_021c9db8(1);func_ov011_021cac3c(s->cur258);break;
  case 0:func_ov000_021af3ec(0,66,func_02013980());func_ov011_021cef84();func_ov011_021cd690(s->a268);func_ov011_021c9db8(0);break;
  }
  s->prev270=s->cur270;s->prev=s->cur;s->prev258=s->cur258;
 }
 if(func_ov011_021cf218())func_ov011_021ca908();
}










