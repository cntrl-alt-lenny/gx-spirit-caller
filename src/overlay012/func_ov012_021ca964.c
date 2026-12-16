typedef unsigned int u32;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
typedef struct { Req r[3]; } Requests;
typedef struct { unsigned active:1,enabled:1,pad:5,x:9,y:9,pad2:7; unsigned a:8,b:8,pad3:16; unsigned rest[3]; } State;
typedef struct { unsigned f:4; } Nibble;
struct Mode3 { unsigned f:3; };
typedef struct { unsigned pad:9, mode:2, bit11:1; } SysFlags;
typedef struct { unsigned pad:16,mode:2,num:8,flag:1; } Flags;
extern char *GetSystemWork(void);
extern void func_020018d4(int);
extern void func_02005800(int);
extern int func_0200a3b8(void),func_0200a40c(void);
extern void func_0201e7e0(void);
extern void func_0201ef90(int *,int *,int *,int,int,int,Req *,int,int,Out *);
extern void func_0202c070(int);
extern int func_02037208(int,int,int,int),func_020373cc(int,int,int,int);
extern void func_0208c940(void);
extern void func_ov000_021ab520(int,int),func_ov000_021ab5ac(int,int),func_ov000_021ab6ec(int,int),func_ov000_021ab8b4(int),func_ov000_021ab8f8(void);
extern void func_ov000_021ac478(State *,unsigned,unsigned,unsigned,unsigned);
extern void func_ov000_021ac508(int *,int,int),func_ov000_021ac530(void *,int),func_ov000_021ac538(void *,unsigned),func_ov000_021ac560(void *,unsigned);
extern void func_ov000_021ace84(unsigned),func_ov000_021acebc(void);
extern int func_ov000_021ad3e8(void);
extern void func_ov000_021adb70(void),func_ov000_021adc30(unsigned),func_ov000_021aed18(unsigned),func_ov000_021af338(unsigned),func_ov000_021af368(int),func_ov000_021af3d0(unsigned);
/* The original call omits the callback parameter of the C definition. */
extern int func_ov002_021b1200();
extern void func_ov012_021c9d8c(void),func_ov012_021c9e1c(void),func_ov012_021ca2a0(void),func_ov012_021ca450(void),func_ov012_021ca814(int);
extern void func_ov000_021b282c(int);
extern char data_021040ac[],data_02104f4c[],data_ov012_021cc6a0[],data_ov012_021cc6dc[];
extern Requests data_ov012_021cc180;
extern Req data_ov012_021cc0b0;
extern int data_ov012_021cc788[],data_ov012_021cc794[],data_ov012_021cc7a0[],data_ov012_021cc78c[],data_ov012_021cc798[],data_ov012_021cc7c8[],data_ov012_021cc790[],data_ov012_021cc79c[],data_ov012_021cc7d4[],data_ov012_021cc75c[],data_ov012_021cc760[],data_ov012_021cc764[];
extern Out data_ov012_021cc7f4,data_ov012_021cc7fc,data_ov012_021cc804,data_ov012_021cc780;
extern unsigned short data_ov012_021cc080[][2],data_ov012_021cc078[][2];
extern int data_ov012_021cc07c[];
extern unsigned char data_ov012_021cc06c[][2];
static inline int set_attrs(State *entry, const unsigned char *pair) {
 unsigned char a=pair[0];
 func_ov000_021ac508((int *)entry,a,pair[1]);
 return a;
}
int func_ov012_021ca964(void) {
 char *p=data_ov012_021cc6dc;
 Requests requests;
 Req request;
 int i;
 State *entry;
 unsigned char a;
 func_ov000_021ab520(0,0x3f);
 func_ov000_021ab5ac(0,-16);
 func_ov000_021ab520(1,0x3f);
 func_ov000_021ab5ac(1,-16);
 func_ov000_021ab8f8();
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a & 0x43)|0x3e90;
 *(volatile unsigned short *)0x04000008=(*(volatile unsigned short *)0x04000008 & ~3)|2;
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a & ~3)|3;
 func_ov012_021ca814(*(int *)(data_ov012_021cc6a0+0x198));
 requests=data_ov012_021cc180;
 func_0201e7e0();
 func_0201ef90(data_ov012_021cc788,data_ov012_021cc794,data_ov012_021cc7a0,0,0,1,&requests.r[0],0,0x3e,&data_ov012_021cc7f4);
 func_0201e7e0();
 func_0201ef90(data_ov012_021cc78c,data_ov012_021cc798,data_ov012_021cc7c8,0x3ac0,0x3e,1,&requests.r[1],0,0x40,&data_ov012_021cc7fc);
 func_0201e7e0();
 func_0201ef90(data_ov012_021cc790,data_ov012_021cc79c,data_ov012_021cc7d4,0x5ac0,0x7e,1,&requests.r[2],0,0x20,&data_ov012_021cc804);
 request=data_ov012_021cc0b0;
 func_0201e7e0();
 func_0201ef90(data_ov012_021cc75c,data_ov012_021cc760,data_ov012_021cc764,0x1d680,0x40,2,&request,0,0x20,&data_ov012_021cc780);
 func_ov002_021b1200();
 func_0202c070(((struct Mode3 *)(data_02104f4c+4))->f);
 func_ov000_021acebc();func_ov000_021ace84(1);func_ov000_021aed18(1);func_ov000_021af3d0(1);func_ov000_021ad3e8();func_ov000_021adc30(9);func_ov000_021adb70();func_ov000_021af338(12);func_ov000_021af368(0x120);
 *(volatile unsigned short *)0x0400000c &= ~3;
 *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e & ~3)|1;
 func_ov012_021ca2a0();
 if(*(int *)(data_021040ac+0x3c)==1 && ((SysFlags *)(GetSystemWork()+0x900))->mode==0) func_02037208(0x53,-1,0,1);
 if(*(int *)(data_021040ac+0x3c)==1) *(int *)(data_021040ac+0x3c)=0;
 ((Nibble *)(p+0x160))->f=*(int *)(data_021040ac+0x3c);
 ((Flags *)(p+0x16c))->mode=2;
 func_ov012_021ca450();func_020018d4(0x80);
 ((Flags *)(p+0x16c))->num=0x3c;
 ((Flags *)(p+0x16c))->flag=func_0200a3b8();
 entry=(State *)(p+0x130);
 for(i=0;(unsigned)i<1;i++,entry++) {
 func_ov000_021ac478(entry,data_ov012_021cc078[(unsigned)i][0],data_ov012_021cc078[(unsigned)i][1],data_ov012_021cc080[(unsigned)i][0],data_ov012_021cc080[(unsigned)i][1]);
 func_ov000_021ac530(entry,data_ov012_021cc07c[(unsigned)i]);
 a=set_attrs(entry,data_ov012_021cc06c[(unsigned)i]);
 ((unsigned *)entry)[2]=(((unsigned *)entry)[2]&~0xff)|(unsigned char)i;
 *(State **)(p+0x144+(unsigned)i*4)=entry;
 if(func_0200a40c()==0) {func_ov000_021ac538(entry,0);func_ov000_021ac560(entry,0);}
 else if(((Flags *)(p+0x16c))->flag==0) func_ov000_021ac508((int *)entry,a,0);
 }
 func_02005800((int)func_ov012_021c9d8c);func_ov012_021c9e1c();func_0208c940();
 *(volatile unsigned *)0x04001000 |= 0x10000;
 func_ov000_021b282c(1);
 if(((SysFlags *)(GetSystemWork()+0x900))->mode!=0) ((SysFlags *)(GetSystemWork()+0x900))->mode=0;
 else {*(int *)(data_021040ac+0xb80)=*(int *)(data_021040ac+0xb7c);*(int *)(data_021040ac+0xb7c)=0x23;func_020373cc(0x23,1,0,-1);}
 func_ov000_021ab8b4(0);
 if(((SysFlags *)(GetSystemWork()+0x900))->bit11==0 && (*(int *)(data_021040ac+0x3c)==0 || *(int *)(data_021040ac+0x40)==0)) func_ov000_021ab6ec(0,16);
 else {func_ov000_021ab520(1,0x3f);func_ov000_021ab5ac(1,-16);func_ov000_021ab520(0,0x3f);func_ov000_021ab5ac(0,-16);func_ov000_021ab8f8();}
 return 1;
}

