typedef unsigned int u32;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
typedef struct { int a,b,c; } Triple;
typedef struct { unsigned active:1,enabled:1,pad:5,x:9,y:9,pad2:7; unsigned a:8,b:8,pad3:16; unsigned id:8,other:24; unsigned rest[2]; } Actor;
struct View { char pad[0x1c8]; Actor *actors[5]; char p1[0x20]; int index,timer; Triple pos; char p2[0xc]; int savedX,savedY; char p3[0x44]; unsigned a268:5,kind:4,effect:4,z268:19; unsigned w26c; unsigned index270:8,z270:24; unsigned w274,w278,w27c; unsigned a280:9,flag9:1,b280:12,special:1,z280:9; unsigned a284:20,value:8,z284:4; int w288; };
extern struct View data_ov011_021d3f5c;
extern const Req data_ov011_021d3008[4],data_ov011_021d2ee4;
extern Out data_ov011_021d4098,data_ov011_021d40a0,data_ov011_021d40a8,data_ov011_021d40b0,data_ov011_021d4000;
extern int data_ov011_021d4008,data_ov011_021d401c,data_ov011_021d4030,data_ov011_021d400c,data_ov011_021d4020,data_ov011_021d4040,data_ov011_021d4010,data_ov011_021d4024,data_ov011_021d4060,data_ov011_021d4014,data_ov011_021d4028,data_ov011_021d4094,data_ov011_021d3fdc,data_ov011_021d3fe0,data_ov011_021d3fe4;
extern struct Settings {unsigned word,mode:3;} data_02104e6c; extern char data_ov011_021d3f20[],data_02103fcc[];
extern Actor data_ov011_021d40c0[5];
typedef struct { unsigned short a,b; } Pair;
extern const Pair data_ov011_021d2f08[],data_ov011_021d2ef4[];
extern const unsigned char data_ov011_021d2ec4[][2];
extern void func_0201e78c(void);
extern void func_0201ef3c(int *,int *,int *,int,int,int,Req *,int,int,Out *);
/* The forwarding C definition discards r0, but this caller consumes it. */
extern int func_02013980(void);
extern void func_ov000_021af3ec(int,int,int),func_ov000_021acddc(void),func_ov000_021aec2c(int),func_ov000_021ada90(void),func_ov011_021ca244(void),func_020018b4(int);
extern int func_0202ada4(int);
extern void func_ov000_021b1114(void);
extern void func_0202c01c(int);
extern int func_ov011_021cc404(Actor *);
extern void func_ov000_021ac398(Actor *,unsigned,unsigned,unsigned,unsigned),func_ov000_021ac450(Actor *,int (*)(Actor *)),func_ov000_021ac428(int *,int,int);
extern void func_ov011_021d2b74(void *),func_ov011_021d0b58(void);
extern int func_ov011_021d0b74(void);
extern void func_ov011_021d0d94(int,unsigned),func_ov011_021d1104(int,unsigned),func_ov011_021d0ec8(int,int,int),func_020057e4(void (*)(void)),GX_DispOn(void),func_ov000_021b2740(int);
extern void func_ov011_021ce260(int),func_ov011_021ca59c(void),func_02018e98(int,int *,int *);
extern unsigned func_02019150(int),func_0201b6a4(int);
extern void func_ov011_021ce270(int,int),func_ov011_021cace0(int);
typedef struct {char pad[28];unsigned id:8,rest:24;} Record;
extern char *func_02018b60(void);
extern int func_ov011_021cd210(int,int *,int *);
extern void func_ov011_021cbb44(int,int),func_ov011_021ce0cc(int,int,int),func_ov011_021ca520(void),func_ov011_021c9cc0(void),func_ov011_021ccf60(void),func_ov011_021cb43c(void),func_ov000_021ab60c(int,int);
extern char *GetSystemWork(void); extern void func_ov011_021c9fcc(void); typedef struct { Req a[4]; } Config;
int func_ov011_021cb4b0(void) {
 Config cfg; Req extra; int x,y;
 struct View *s=&data_ov011_021d3f5c;
 Actor *actor; int i; int j; unsigned id;
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a&0x43)|0xfc90;
 *(volatile unsigned short *)0x04000008=(*(volatile unsigned short *)0x04000008&~3)|2;
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a&~3)|3;
 *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e&~3)|2;
 cfg=*(const Config *)data_ov011_021d3008;
 func_0201e78c();
 func_0201ef3c(&data_ov011_021d4008,&data_ov011_021d401c,&data_ov011_021d4030,0,0,1,&cfg.a[0],0,64,&data_ov011_021d4098);
 func_0201e78c();
 func_0201ef3c(&data_ov011_021d400c,&data_ov011_021d4020,&data_ov011_021d4040,0x2000,64,1,&cfg.a[1],0,32,&data_ov011_021d40a0);
 func_0201e78c();
 func_0201ef3c(&data_ov011_021d4010,&data_ov011_021d4024,&data_ov011_021d4060,0x4000,96,1,&cfg.a[2],0,96,&data_ov011_021d40a8);
 func_0201e78c();
 func_0201ef3c(&data_ov011_021d4014,&data_ov011_021d4028,&data_ov011_021d4094,0xdd80,352,1,&cfg.a[3],0,64,&data_ov011_021d40b0);
 extra=data_ov011_021d2ee4;
 func_0201e78c();
 func_0201ef3c(&data_ov011_021d3fdc,&data_ov011_021d3fe0,&data_ov011_021d3fe4,0x1d680,64,2,&extra,0,32,&data_ov011_021d4000);
 func_ov000_021af3ec(0,66,func_02013980()); func_ov000_021acddc();func_ov000_021aec2c(1);func_ov000_021ada90();func_ov011_021ca244();func_020018b4(128);
 func_0202ada4((int)data_ov011_021d3f20);func_ov000_021b1114();
 func_0202c01c(data_02104e6c.mode);
 for(i=0;i<5u;i++) {
 actor=&data_ov011_021d40c0[i];
 func_ov000_021ac398(actor,data_ov011_021d2ef4[i].a,data_ov011_021d2ef4[i].b,data_ov011_021d2f08[i].a,data_ov011_021d2f08[i].b);
 func_ov000_021ac450(actor,func_ov011_021cc404);
 func_ov000_021ac428((int *)actor,data_ov011_021d2ec4[i][0],data_ov011_021d2ec4[i][1]);
 actor->id=(unsigned char)i;
 s->actors[i]=actor;
 }
 func_ov011_021d2b74((char *)s+0x2a0);func_ov011_021d0b58();
 for(j=0;j<10;j++)func_ov011_021d0b74();
 func_ov011_021d0d94(0,0);
 for(j=1;j<10;j++) {func_ov011_021d0d94(j,1);func_ov011_021d1104(j,0);func_ov011_021d0ec8(j,((j-1)<<8)+0xd880,0);}
 func_020057e4(func_ov011_021c9fcc);GX_DispOn();
 *(volatile unsigned *)0x04001000 |=0x10000;
 func_ov000_021b2740(0);
 s->value=*(int *)(data_02103fcc+0x48);*(int *)(data_02103fcc+0x48)=0;
 if(s->special) {s->w288=0;s->kind=1;func_ov011_021ce260(1);func_ov011_021ca59c();s->w274&=0xffe01fff;
 *(volatile unsigned short *)0x0400000c &=~3;
 *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e&~3)|1;
 } else {
 func_02018e98(0,&x,&y);s->effect=func_02019150(0);s->kind=s->effect;
 if(x==-1) {s->index=0;s->timer=0x19000;*(Triple *)((char *)s+0x208)=*(Triple *)((char *)s+0x1fc);func_ov011_021ce270(0,0);s->flag9=1;func_ov011_021cace0(0);}
 else {s->savedX=x;s->savedY=y;s->index270=0;
 if(((Record *)func_02018b60())->id) {id=((Record *)func_02018b60())->id;if(func_0201b6a4(id))s->index270=func_ov011_021cd210(id,&x,&y);((Record *)func_02018b60())->id=0;}
 func_ov011_021cbb44(x,y);func_ov011_021ce0cc(1,1,1);
 func_ov011_021ca520();}
 }
 func_ov011_021c9cc0();func_ov011_021ccf60();
 func_ov011_021cb43c();if(!(((struct System {char pad[0x900];unsigned a:11,b:1;} *)GetSystemWork())->b))func_ov000_021ab60c(0,16);
 return 1;
}
