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
extern struct Primary data_ov011_021d3f20;
extern struct State data_ov011_021d3f5c;
extern char *GetSystemWork(void);
extern int func_02013948(int);
extern int func_02018b14(void);
extern unsigned int func_020190f0(void);
extern char *func_0202c06c(int id);
extern int func_ov000_021b1d54(char *);
extern void func_ov000_021ab40c(int,int);
extern int func_ov000_021ab5ec(void);
extern void func_ov000_021ab660(int,int);
extern unsigned int func_ov000_021ac680(void *);
extern void func_ov000_021ae288(unsigned int,int,int,unsigned int);
extern int func_ov000_021ae380(void);
extern unsigned func_ov000_021ae3a0(void);
extern int func_ov000_021af390(void);
extern void func_ov011_021c9f5c(void);
extern void func_ov011_021ca520(void);
extern void func_ov011_021ca550(void);
extern unsigned func_ov011_021ca584(void);
extern void func_ov011_021ca59c(void);
extern unsigned func_ov011_021ca5b4(void);
/* This call supplies no argument; the assembly callee does not read one. */
extern void func_ov011_021ca5e4(void);
extern void func_ov011_021caaf8(int,int);
extern void func_ov011_021cb154(void);
extern void func_ov011_021cc310(void);
extern int func_ov011_021cc718(void);
extern void func_ov011_021cce78(void);
extern void func_ov011_021cd574(void);
extern unsigned func_ov011_021cdab8(void);
extern void func_ov011_021cdad0(void);
extern int func_ov011_021cdb14(int);
extern void func_ov011_021cef84(void);
extern int func_ov011_021cef9c(void);
extern int func_ov011_021cf218(void);
extern void func_ov011_021cf98c(void);
extern void func_ov011_021cfa34(int);
extern void func_ov011_021cfa60(void);
extern void func_ov011_021cfb08(void);
extern unsigned int func_ov011_021d0f38(int);
extern int func_ov011_021d0f64(int);
extern void func_ov011_021cc734(void);
int func_ov011_021d01e0(void) {
 struct State *s=&data_ov011_021d3f5c;
 int result=0;
 int a,b,ready,n;
 switch(data_ov011_021d3f20.state) {
 case 0:
  func_ov011_021cb154(); func_ov011_021cd574(); break;
 case 6:
  func_ov011_021ca59c();
  switch(s->mode) {
  case 1:
   *(volatile unsigned short *)0x0400000c &= ~3;
   *(volatile unsigned short *)0x0400000e = (*(volatile unsigned short *)0x0400000e & ~3)|1;
   func_ov011_021ca550(); break;
  case 0:
   *(volatile unsigned short *)0x0400000c &= ~3;
   *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & ~3)|1;
   break;
  }
  s->state++;
 case 7:
  a=0x4b4; b=a+1;
  ready=func_ov011_021cdab8()==0;
  if(func_ov000_021ac680((char *)s+0x178)) {a=0x51f;ready=1;b=a+4;}
  else if(func_ov000_021ac680((char *)s+0x1a0)) {a=0x51e;ready=1;b=a+4;}
  func_ov011_021ca5e4(); func_ov011_021cd574();
  if(func_ov011_021ca584()!=0) break;
  if(ready==0 && func_ov011_021cef9c()==0) break;
  if(func_ov000_021af390()!=0) break;
  if(s->mode==1) {
   if(func_ov011_021cdab8()==0) n=0; else n=func_ov011_021cc718();
   n=func_02013948(n+func_020190f0());
   if(n!=s->category) {s->category=n;func_ov011_021caaf8(n,0);}
  }
  if(ready) {
   a=func_ov000_021b1d54(func_0202c06c(a));
   n=func_ov000_021b1d54(func_0202c06c(b));
   func_ov000_021ae288(0,a,n,1);func_ov000_021ab40c(0,1);s->state++;
  } else {
   if(func_ov011_021d0f38(s->selection)==1) {
    n=func_ov011_021d0f64(s->selection);
    if(func_ov011_021cdb14(n)) s->state=10;
    else {
     a=func_ov000_021b1d54(func_0202c06c(a));
     n=func_ov000_021b1d54(func_0202c06c(b));
     func_ov000_021ae288(0,a,n,1);func_ov000_021ab40c(0,1);s->state++;
    }
    func_ov011_021cc734();func_ov011_021cdad0();func_ov011_021cef84();
   } else {
    s->state=10;func_ov011_021cc734();func_ov011_021cdad0();func_ov011_021cef84();
   }
  }
  func_ov011_021c9f5c();break;
 case 8:
  func_ov011_021cd574();
  if(func_ov000_021ae380()) {
   if(func_ov000_021ae3a0()==0) func_ov011_021cf98c();
   else if(func_ov000_021ac680((char *)s+0x178)) func_ov011_021cfa60();
   else if(func_ov000_021ac680((char *)s+0x1a0)) func_ov011_021cfa60();
   else switch(func_ov000_021ae3a0()) {
    case 1:s->state=10;break;
    case 2:func_ov011_021cf98c();break;
   }
  }break;
 case 10:
  func_ov011_021cd574();
  if(func_ov011_021cef9c()) {func_ov011_021cfa34(0);s->f278lo=2;}break;
 case 11:
  func_ov011_021cd574();
  if(func_ov011_021cf218()) {
   if(func_02018b14()) {func_ov011_021cfa60();func_ov011_021ca59c();}
   else {func_ov011_021ca520();s->state=0;func_ov011_021cc310();s->f268 &= ~15;func_ov011_021cce78();s->f270 &= ~0x10000000;}
  }break;
 case 12:
  if(func_ov011_021ca5b4()) func_ov011_021ca584();
  func_ov011_021cd574();
  if(s->timer) s->timer--;
  if(s->timer==0) {
   if(((struct System *)GetSystemWork())->flag==0) func_ov000_021ab660(0,16);
   s->state++;
  }
  func_ov011_021cb154();break;
 case 13:
  func_ov011_021cd574();if(func_ov000_021ab5ec()) result=1;break;
 default:func_ov011_021cfb08();break;
 }
 return result;
}


