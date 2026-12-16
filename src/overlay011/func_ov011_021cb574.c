typedef unsigned int u32;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
typedef struct { int a,b,c; } Triple;
typedef struct { unsigned active:1,enabled:1,pad:5,x:9,y:9,pad2:7; unsigned a:8,b:8,pad3:16; unsigned id:8,other:24; unsigned rest[2]; } Actor;
struct View { char pad[0x1c8]; Actor *actors[5]; char p1[0x20]; int index,timer; Triple pos; char p2[0xc]; int savedX,savedY; char p3[0x44]; unsigned a268:5,kind:4,effect:4,z268:19; unsigned w26c; unsigned index270:8,z270:24; unsigned w274,w278,w27c; unsigned a280:9,flag9:1,b280:12,special:1,z280:9; unsigned a284:20,value:8,z284:4; int w288; };
extern struct View data_ov011_021d403c;
extern const Req data_ov011_021d30f8[4],data_ov011_021d2fd4;
extern Out data_ov011_021d4178,data_ov011_021d4180,data_ov011_021d4188,data_ov011_021d4190,data_ov011_021d40e0;
extern int data_ov011_021d40e8,data_ov011_021d40fc,data_ov011_021d4110,data_ov011_021d40ec,data_ov011_021d4100,data_ov011_021d4120,data_ov011_021d40f0,data_ov011_021d4104,data_ov011_021d4140,data_ov011_021d40f4,data_ov011_021d4108,data_ov011_021d4174,data_ov011_021d40bc,data_ov011_021d40c0,data_ov011_021d40c4;
extern struct Settings {unsigned word,mode:3;} data_02104f4c; extern char data_ov011_021d4000[],data_021040ac[];
extern Actor data_ov011_021d41a0[5];
typedef struct { unsigned short a,b; } Pair;
extern const Pair data_ov011_021d2ff8[],data_ov011_021d2fe4[];
extern const unsigned char data_ov011_021d2fb4[][2];
extern void func_0201e7e0(void);
extern void func_0201ef90(int *,int *,int *,int,int,int,Req *,int,int,Out *);
/* The forwarding C definition discards r0, but this caller consumes it. */
extern int func_020139b4(void);
extern void func_ov000_021af4d8(int,int,int),func_ov000_021acebc(void),func_ov000_021aed18(int),func_ov000_021adb70(void),func_ov011_021ca324(void),func_020018d4(int);
extern int func_0202adf8(int);
/* Original caller leaves r0 from the preceding call as callback argument. */
/* This call sets no argument registers although the C definition takes a callback. */
extern int func_ov002_021b1200();
extern void func_0202c070(int);
extern int func_ov011_021cc4c8(Actor *);
extern void func_ov000_021ac478(Actor *,unsigned,unsigned,unsigned,unsigned),func_ov000_021ac530(Actor *,int (*)(Actor *)),func_ov000_021ac508(int *,int,int);
extern void func_ov011_021d2c64(void *),func_ov011_021d0c1c(void);
extern int func_ov011_021d0c38(void);
extern void func_ov011_021d0e58(int,unsigned),func_ov011_021d11c8(int,unsigned),func_ov011_021d0f8c(int,int,int),func_02005800(int),func_0208c940(void),func_ov000_021b282c(int);
extern void func_ov011_021ce324(int),func_ov011_021ca67c(void),func_02018ecc(int,int *,int *);
extern unsigned func_02019184(int),func_0201b6e4(int);
extern void func_ov011_021ce334(int,int),func_ov011_021cada4(int);
typedef struct {char pad[28];unsigned id:8,rest:24;} Record;
extern char *func_02018b94(void);
extern int func_ov011_021cd2d4(int,int *,int *);
extern void func_ov011_021cbc08(int,int),func_ov011_021ce190(int,int,int),func_ov011_021ca600(void),func_ov011_021c9da0(void),func_ov011_021cd024(void),func_ov011_021cb500(void),func_ov000_021ab6ec(int,int);
extern char *GetSystemWork(void); extern void func_ov011_021ca0ac(void); typedef struct { Req a[4]; } Config;
int func_ov011_021cb574(void) {
 Config cfg; Req extra; int x,y;
 struct View *s=&data_ov011_021d403c;
 Actor *actor; int i; int j; unsigned id;
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a&0x43)|0xfc90;
 *(volatile unsigned short *)0x04000008=(*(volatile unsigned short *)0x04000008&~3)|2;
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a&~3)|3;
 *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e&~3)|2;
 cfg=*(const Config *)data_ov011_021d30f8;
 func_0201e7e0();
 func_0201ef90(&data_ov011_021d40e8,&data_ov011_021d40fc,&data_ov011_021d4110,0,0,1,&cfg.a[0],0,64,&data_ov011_021d4178);
 func_0201e7e0();
 func_0201ef90(&data_ov011_021d40ec,&data_ov011_021d4100,&data_ov011_021d4120,0x2000,64,1,&cfg.a[1],0,32,&data_ov011_021d4180);
 func_0201e7e0();
 func_0201ef90(&data_ov011_021d40f0,&data_ov011_021d4104,&data_ov011_021d4140,0x4000,96,1,&cfg.a[2],0,96,&data_ov011_021d4188);
 func_0201e7e0();
 func_0201ef90(&data_ov011_021d40f4,&data_ov011_021d4108,&data_ov011_021d4174,0xdd80,352,1,&cfg.a[3],0,64,&data_ov011_021d4190);
 extra=data_ov011_021d2fd4;
 func_0201e7e0();
 func_0201ef90(&data_ov011_021d40bc,&data_ov011_021d40c0,&data_ov011_021d40c4,0x1d680,64,2,&extra,0,32,&data_ov011_021d40e0);
 func_ov000_021af4d8(0,66,func_020139b4()); func_ov000_021acebc();func_ov000_021aed18(1);func_ov000_021adb70();func_ov011_021ca324();func_020018d4(128);
 func_0202adf8((int)data_ov011_021d4000);func_ov002_021b1200();
 func_0202c070(data_02104f4c.mode);
 for(i=0;i<5u;i++) {
 actor=&data_ov011_021d41a0[i];
 func_ov000_021ac478(actor,data_ov011_021d2fe4[i].a,data_ov011_021d2fe4[i].b,data_ov011_021d2ff8[i].a,data_ov011_021d2ff8[i].b);
 func_ov000_021ac530(actor,func_ov011_021cc4c8);
 func_ov000_021ac508((int *)actor,data_ov011_021d2fb4[i][0],data_ov011_021d2fb4[i][1]);
 actor->id=(unsigned char)i;
 s->actors[i]=actor;
 }
 func_ov011_021d2c64((char *)s+0x2a0);func_ov011_021d0c1c();
 for(j=0;j<10;j++)func_ov011_021d0c38();
 func_ov011_021d0e58(0,0);
 for(j=1;j<10;j++) {func_ov011_021d0e58(j,1);func_ov011_021d11c8(j,0);func_ov011_021d0f8c(j,((j-1)<<8)+0xd880,0);}
 func_02005800((int)func_ov011_021ca0ac);func_0208c940();
 *(volatile unsigned *)0x04001000 |=0x10000;
 func_ov000_021b282c(0);
 s->value=*(int *)(data_021040ac+0x48);*(int *)(data_021040ac+0x48)=0;
 if(s->special) {s->w288=0;s->kind=1;func_ov011_021ce324(1);func_ov011_021ca67c();s->w274&=0xffe01fff;
 *(volatile unsigned short *)0x0400000c &=~3;
 *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e&~3)|1;
 } else {
 func_02018ecc(0,&x,&y);s->effect=func_02019184(0);s->kind=s->effect;
 if(x==-1) {s->index=0;s->timer=0x19000;*(Triple *)((char *)s+0x208)=*(Triple *)((char *)s+0x1fc);func_ov011_021ce334(0,0);s->flag9=1;func_ov011_021cada4(0);}
 else {s->savedX=x;s->savedY=y;s->index270=0;
 if(((Record *)func_02018b94())->id) {id=((Record *)func_02018b94())->id;if(func_0201b6e4(id))s->index270=func_ov011_021cd2d4(id,&x,&y);((Record *)func_02018b94())->id=0;}
 func_ov011_021cbc08(x,y);func_ov011_021ce190(1,1,1);
 func_ov011_021ca600();}
 }
 func_ov011_021c9da0();func_ov011_021cd024();
 func_ov011_021cb500();if(!(((struct System {char pad[0x900];unsigned a:11,b:1;} *)GetSystemWork())->b))func_ov000_021ab6ec(0,16);
 return 1;
}
