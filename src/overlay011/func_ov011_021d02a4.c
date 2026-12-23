typedef unsigned int u32;
struct State {
 char pad[0x258];
 unsigned sel_lo:10; unsigned selection:8; unsigned sel_hi:14;
 u32 f25c;
 unsigned f260lo:16; unsigned category:4; unsigned f260hi:12;
 int mode;
 u32 f268,f26c,f270;
 unsigned statlo:13; unsigned state:8; unsigned stathi:11;
 unsigned f278lo:4; unsigned f278hi:28;
 u32 f27c;
 unsigned timerlo:23; unsigned timer:8; unsigned timerhi:1;
};
struct Primary { char pad[0x2b0]; unsigned low:13; unsigned state:8; unsigned high:11; };
struct System { char pad[0x900]; unsigned low:11; unsigned flag:1; unsigned high:20; };
extern struct Primary data_ov011_021d4000;
extern struct State data_ov011_021d403c;
extern char *GetSystemWork(void);
extern int func_0201397c(int);
extern int func_02018b48(void);
extern unsigned int func_02019124(void);
extern char *func_0202c0c0(int id);
extern int func_ov000_021b1e40(char *);
extern void func_ov000_021ab4ec(int,int);
extern int func_ov000_021ab6cc(void);
extern void func_ov000_021ab740(int,int);
extern unsigned int func_ov000_021ac760(void *);
extern void func_ov000_021ae394(unsigned int,int,int,unsigned int);
extern int func_ov000_021ae48c(void);
extern unsigned func_ov000_021ae4ac(void);
extern int func_ov000_021af47c(void);
extern void func_ov011_021ca03c(void);
extern void func_ov011_021ca600(void);
extern void func_ov011_021ca630(void);
extern unsigned func_ov011_021ca664(void);
extern void func_ov011_021ca67c(void);
extern unsigned func_ov011_021ca694(void);
/* This call supplies no argument; the assembly callee does not read one. */
extern void func_ov011_021ca6c4(void);
extern void func_ov011_021cabbc(int,int);
extern void func_ov011_021cb218(void);
extern void func_ov011_021cc3d4(void);
extern int func_ov011_021cc7dc(void);
extern void func_ov011_021ccf3c(void);
extern void func_ov011_021cd638(void);
extern unsigned func_ov011_021cdb7c(void);
extern void func_ov011_021cdb94(void);
extern int func_ov011_021cdbd8(int);
extern void func_ov011_021cf048(void);
extern int func_ov011_021cf060(void);
extern int func_ov011_021cf2dc(void);
extern void func_ov011_021cfa50(void);
extern void func_ov011_021cfaf8(int);
extern void func_ov011_021cfb24(void);
extern void func_ov011_021cfbcc(void);
extern unsigned int func_ov011_021d0ffc(int);
extern int func_ov011_021d1028(int);
extern void func_ov011_021cc7f8(void);
int func_ov011_021d02a4(void) {
 struct State *s=&data_ov011_021d403c;
 int result=0;
 int a,b,ready,n;
 switch(data_ov011_021d4000.state) {
 case 0:
  func_ov011_021cb218(); func_ov011_021cd638(); break;
 case 6:
  func_ov011_021ca67c();
  switch(s->mode) {
  case 1:
   *(volatile unsigned short *)0x0400000c &= ~3;
   *(volatile unsigned short *)0x0400000e = (*(volatile unsigned short *)0x0400000e & ~3)|1;
   func_ov011_021ca630(); break;
  case 0:
   *(volatile unsigned short *)0x0400000c &= ~3;
   *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & ~3)|1;
   break;
  }
  s->state++;
 case 7:
  a=0x4b4; b=a+1;
  ready=func_ov011_021cdb7c()==0;
  if(func_ov000_021ac760((char *)s+0x178)) {a=0x51f;ready=1;b=a+4;}
  else if(func_ov000_021ac760((char *)s+0x1a0)) {a=0x51e;ready=1;b=a+4;}
  func_ov011_021ca6c4(); func_ov011_021cd638();
  if(func_ov011_021ca664()!=0) break;
  if(ready==0 && func_ov011_021cf060()==0) break;
  if(func_ov000_021af47c()!=0) break;
  if(s->mode==1) {
   if(func_ov011_021cdb7c()==0) n=0; else n=func_ov011_021cc7dc();
   n=func_0201397c(n+func_02019124());
   if(n!=s->category) {s->category=n;func_ov011_021cabbc(n,0);}
  }
  if(ready) {
   a=func_ov000_021b1e40(func_0202c0c0(a));
   n=func_ov000_021b1e40(func_0202c0c0(b));
   func_ov000_021ae394(0,a,n,1);func_ov000_021ab4ec(0,1);s->state++;
  } else {
   if(func_ov011_021d0ffc(s->selection)==1) {
    n=func_ov011_021d1028(s->selection);
    if(func_ov011_021cdbd8(n)) s->state=10;
    else {
     a=func_ov000_021b1e40(func_0202c0c0(a));
     n=func_ov000_021b1e40(func_0202c0c0(b));
     func_ov000_021ae394(0,a,n,1);func_ov000_021ab4ec(0,1);s->state++;
    }
    func_ov011_021cc7f8();func_ov011_021cdb94();func_ov011_021cf048();
   } else {
    s->state=10;func_ov011_021cc7f8();func_ov011_021cdb94();func_ov011_021cf048();
   }
  }
  func_ov011_021ca03c();break;
 case 8:
  func_ov011_021cd638();
  if(func_ov000_021ae48c()) {
   if(func_ov000_021ae4ac()==0) func_ov011_021cfa50();
   else if(func_ov000_021ac760((char *)s+0x178)) func_ov011_021cfb24();
   else if(func_ov000_021ac760((char *)s+0x1a0)) func_ov011_021cfb24();
   else switch(func_ov000_021ae4ac()) {
    case 1:s->state=10;break;
    case 2:func_ov011_021cfa50();break;
   }
  }break;
 case 10:
  func_ov011_021cd638();
  if(func_ov011_021cf060()) {func_ov011_021cfaf8(0);s->f278lo=2;}break;
 case 11:
  func_ov011_021cd638();
  if(func_ov011_021cf2dc()) {
   if(func_02018b48()) {func_ov011_021cfb24();func_ov011_021ca67c();}
   else {func_ov011_021ca600();s->state=0;func_ov011_021cc3d4();s->f268 &= ~15;func_ov011_021ccf3c();s->f270 &= ~0x10000000;}
  }break;
 case 12:
  if(func_ov011_021ca694()) func_ov011_021ca664();
  func_ov011_021cd638();
  if(s->timer) s->timer--;
  if(s->timer==0) {
   if(((struct System *)GetSystemWork())->flag==0) func_ov000_021ab740(0,16);
   s->state++;
  }
  func_ov011_021cb218();break;
 case 13:
  func_ov011_021cd638();if(func_ov000_021ab6cc()) result=1;break;
 default:func_ov011_021cfbcc();break;
 }
 return result;
}


