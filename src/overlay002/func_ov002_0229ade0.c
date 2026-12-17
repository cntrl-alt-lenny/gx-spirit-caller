typedef struct { int values[3]; } Args;
typedef unsigned short u16;
typedef struct { u16 a:1,b:5,c:8,d:1,e:1; } Bits;
typedef struct { u16 side:1, zone:5, slot:8, flags:2; } Position;
typedef struct { u16 value:13,rest:3; u16 other; } Card;
typedef struct { signed char f0,p1,p2,p3; short f4,f6,f8; Bits fa; int fc,f10; } Entry;
typedef struct { Entry first,second; Bits bits; short count; } state_t;
typedef struct { char pad[0xa4]; int count; } Obj;
typedef struct { char pad[0x5a0]; u16 entries[10]; int count,active,selected,timer; } State;
struct FuncOv002022b36f0Self;
struct state_ov002_022b3720_t;
struct AEObj;
struct TextState;
extern state_t data_ov002_022d1690[][4];
extern struct Board { char pad[0x578]; int timer; char space[0x9c]; int first,second,phase,ticks,player,slot; } data_ov002_022d1410;
extern struct { char pad[0x3c]; int a,b; } data_ov002_022d1af8;
extern struct { char pad[0x20]; int flag; } data_ov002_022d1a48;
extern struct { char pad[0x90]; Bits pos; char tail[0x5a]; u16 id; } data_ov002_022d1910;
extern char data_021040ac[],data_ov002_022cd3f4[],data_ov002_022ce950[],data_ov002_022d016c[],data_ov002_022d0f2c[],data_ov002_022d11bc[],data_ov002_022d17f0[],data_ov002_022d1a9c[],data_ov002_022d1ae4[],data_ov002_022d1b7c[];
extern struct { int mode, player; } data_ov002_022cd73c;
extern Card data_ov002_022d0250[];
extern int data_ov002_022d1400[];
extern int func_0202bb40(int,int),func_0202e234(int),func_020317e0(int),func_020373cc(int,int,int,int);
extern unsigned int func_ov002_021b947c(u16);
extern int func_ov002_021b9e00(int,int),func_ov002_021b9e48(int,int);
/* The original caller supplies only two registers; the C thunk has four parameters. */
extern int func_ov002_021b9e90();
/* Original passes 32-bit int in case 32 without u16 narrowing; func_ov002_0229a060.c uses unsigned short. */
extern int func_ov002_021c9504(int,int,int),func_ov002_02299d34(void),func_ov002_0229a060(int);
extern void func_ov002_0229a414(int),func_ov002_0229a68c(int,int);
extern void func_ov002_0229e0bc(Obj *,int),func_ov002_0229e64c(state_t *);
extern void func_ov002_0229f9a4(struct TextState *,int,int,int);
extern void func_ov002_022a57b8(int *,unsigned int,int);
extern void func_ov002_022a60f4(char *,int,int,int);
extern void *func_ov002_022a6324(char *,int,int,int);
extern void func_ov002_022a63d0(char *,int,Bits *),func_ov002_022a6480(void *,Bits *),func_ov002_022a6500(char *,int,Bits *,Bits *),func_ov002_022a6860(char *,int,Bits *,Bits *),func_ov002_022a68ec(char *,Bits *,Bits *);
extern void func_ov002_022a6c34(Obj *,int,int,int);
extern void func_ov002_022a7e00(State *,int,int,int,int),func_ov002_022a7f54(State *,int,int,int,int);
/* The original caller passes BASE in r0 (unused `this` pointer); func_ov002_022a822c.c defines it as (void). */
extern void func_ov002_022a822c(char *);
extern void func_ov002_022a8084(char *,int,int,int),func_ov002_022a8190(char *,int),func_ov002_022a82d4(char *,int),func_ov002_022a8668(int,int,int),func_ov002_022aab4c(char *,int),func_ov002_022aacbc(char *,int);
extern void func_ov002_022ac2fc(struct TextState *,int),func_ov002_022ae9c0(struct AEObj *,u16),func_ov002_022b005c(void *,int,int);
extern void func_ov002_022b36f0(struct FuncOv002022b36f0Self *,int,int),func_ov002_022b3720(struct state_ov002_022b3720_t *,int,int),func_ov002_022b3760(int *,int,int),func_ov002_022b3784(char *,int,int,int);
extern int func_ov002_022b809c(char *,int,int),func_ov002_022b8424(char *,int);
extern void func_ov002_022b8430(char *,Bits,Bits);
#define I(s,o) (*(int *)((s)+(o)))
#define H(s,o) (*(u16 *)((s)+(o)))
#define BOARD data_ov002_022d1410
#define BASE ((char *)&BOARD)
#define MSG data_ov002_022d1b7c
#define ROOT data_ov002_022d0f2c
#define GUI ((char *)&data_ov002_022d1af8)
#define SELECT(a,b,c) func_ov002_022a60f4(BASE,a,b,c)
#define MESSAGE(a,b) func_ov002_022b809c(MSG,a,b)
#define SETCARD(a) func_ov002_022b8424(MSG,a)
#define MODE(a,b) func_ov002_022a57b8(data_ov002_022d1400,a,b)
#define SETPOS(pos,x,y,z) (pos).a=(x); (pos).b=(y); (pos).c=(z); (pos).d=0; (pos).e=0
int func_ov002_0229ade0(int command, Args args) {
 Bits b24s,b24d,b25s,b25d,b27s,b27d,b26,b21,b17,b32,b52,b42s,commonDst,b29s,b34s,b34d,b31s,b23;
 switch(command) {
 case 1: I(ROOT,0xdc)=0x2a30; return 1;
 case 24: {
  unsigned int v=(unsigned int)args.values[0]; int card=data_ov002_022d0250[(u16)v].value;
  b24s=*(Bits *)&args.values[1];b24d=*(Bits *)&args.values[2];
  switch((u16)(v>>16)) {
   case 0: case 1: case 3: case 4:
    if(b24d.b!=15) { func_ov002_022b8430(MSG,b24s,b24d); MESSAGE(12,0); SETCARD(card); func_ov002_022a6500(BASE,card,&b24s,&b24d); break; }
   case 2: case 5: case 6: case 7: case 8:
    func_ov002_022a6860(BASE,card,&b24s,&b24d); break;
  }
  if(func_020317e0(card) && b24d.b>=5 && b24d.b<=9) func_0202bb40(card,1);
  return 1;
 }
 case 25: {  { b25s=*(Bits *)&args.values[1];b25d=*(Bits *)&args.values[2]; func_ov002_022a68ec(BASE,&b25s,&b25d); } return 1; }
 case 27: {
  b27s=*(Bits *)&args.values[0]; int *value=&args.values[1]; int b,c,a; c=b27s.c; b=b27s.b; a=b27s.a;
  Entry *p=func_ov002_022a6324(BASE,a,b,c);
  if(p && p->f0) p->fc=*value;
  else {  int d=b27s.d,e=b27s.e; b27d.a=(u16)a; b27d.b=(u16)b; b27d.c=(u16)c; b27d.d=(u16)d; b27d.e=(u16)e; func_ov002_022a63d0(BASE,*value,&b27d); }
  return 1;
 }
 case 26: { b26=*(Bits *)&args.values[0]; int flag=(int)args.values[1]; func_ov002_022a6480(BASE,&b26);
  if(b26.b<=4 && b26.d && flag) { Entry *p; MESSAGE(11,0); p=func_ov002_022a6324(BASE,b26.a,b26.b,0); if(p && p->f0) func_0202bb40(p->fc,1); } return 1; }
 case 20: case 22: { int b=args.values[1],a=args.values[0]; state_t *p; if(b<12) p=0; else p=&data_ov002_022d1690[a][b-12]; func_ov002_0229e64c(p); return 1; }
 case 7: { int a=(int)args.values[0],b=(int)args.values[1],c=(int)args.values[2]; SELECT(a,b,c); return 1; }
 case 23: { unsigned a=(unsigned)args.values[0],b=(unsigned)args.values[1]; int x=(unsigned char)a,aa=(unsigned char)((u16)a>>8),y=(unsigned char)b,bb=(unsigned char)((u16)b>>8);
  if(aa) func_ov002_022a6c34((Obj *)BASE,x,y,bb);
  else {  b23.a=x; b23.b=y; b23.c=bb; b23.d=1; b23.e=0; data_ov002_022d1910.pos=b23; BOARD.timer=32; }
  { int delay=I(ROOT,0xd4); I(ROOT,0xd4)=delay<32?32:delay; } return 1; }
 case 5: { int *a=&args.values[0]; MODE(4,a[0]); func_ov002_022b3720((void *)GUI,a[0],7); func_ov002_022b005c(data_ov002_022d1ae4,a[0],7); func_ov002_022aacbc(BASE,7); SELECT(a[0],-1,0); I(ROOT,0xdc)=0x2a30; return 1; }
 case 4: { int *x=&args.values[0],*y=&args.values[1]; if(args.values[1]==3) { BOARD.player=*x; BOARD.phase=1; BOARD.slot=-1; } else if(I(data_ov002_022d016c,0xcf8)==3) BOARD.phase=0;
  func_ov002_022b3720((void *)GUI,*x,*y); func_ov002_022b005c(data_ov002_022d1ae4,*x,*y); MODE(3,*y); SELECT(*x,-1,0); return 1; }
 case 9: { int a=(int)args.values[0]; BOARD.player=a; BOARD.phase=1; BOARD.slot=-1; return 1; }
 case 12: { int *x=&args.values[0],*y=&args.values[1]; int mode=I(BASE,0x634)>4?2:1; SELECT(I(data_ov002_022cd3f4,0),I(data_ov002_022cd3f4,0x1c),0); MODE(5,mode); MESSAGE(2,(u16)*x|((unsigned)(u16)*y<<16)); return 1; }
 case 10: BOARD.phase=3; return 1;
 case 11: { int a=args.values[0]; int *b=&args.values[1],*c=&args.values[2]; BOARD.phase=2; if(BOARD.slot<0) BOARD.ticks=0; { int t=BOARD.ticks; BOARD.ticks=t>=128?128:t; } BOARD.slot=a; SELECT(BOARD.player,BOARD.slot,0); if(*c>=0) func_ov002_022a8668((int)BASE,*b,*c); return 1; }
 case 3: func_ov002_022ae9c0((void *)data_ov002_022d1a9c,1); func_ov002_022a822c(BASE); func_ov002_022a82d4(BASE,1); return 1;
 case 40: case 43: { int *x=&args.values[0],*y=&args.values[1]; unsigned int packed=args.values[2]; u16 value=packed>>16; u16 result=func_ov002_021b947c((u16)packed)>>16; if(command!=43)value=result; func_ov002_022a7e00((State *)BASE,*x,*y,value,command==43); return 1; }
 case 41: case 44: I(BASE,0x5b4)=0; return 1;
 case 42: case 45: { int *x=&args.values[0],*y=&args.values[1]; unsigned int packed=args.values[2]; int value=(u16)(packed>>16); int result=(u16)(func_ov002_021b947c((u16)packed)>>16); 
  if(command!=45)value=result; func_ov002_022a7f54((State *)BASE,*x,*y,value,command==45); SELECT(*x,*y,result);
  int side=*x,slot=*y; SETPOS(commonDst,0,0,0); SETPOS(b42s,side,slot,result); func_ov002_022b8430(MSG,b42s,commonDst); MESSAGE(7,command==45); return 1; }
 case 39: { int *x=&args.values[0],*y=&args.values[1]; int i; for(i=0;i<5;i++) if((*y>>i)&1) { Entry *p=func_ov002_022a6324(BASE,*x,0,i); if(p && p->f0) { p->fc=func_ov002_021c9504(*x,i,0); p->f10=32; } } SELECT(*x,2,0); MESSAGE(22,(u16)*x|((unsigned)(u16)*y<<16)); return 1; }
 case 49: { int a=(int)args.values[0],b=(int)args.values[1],c=(int)args.values[2]; func_ov002_0229f9a4((void *)data_ov002_022d11bc,a,b,c); return 1; }
 case 50: { int *a=&args.values[0]; func_ov002_022ac2fc((void *)data_ov002_022d11bc,a[1]); return 1; }
 case 46: { int a=(int)args.values[0],b=(int)args.values[1],c=(int)args.values[2]; func_ov002_022a8084(BASE,a,b,c); return 1; }
 case 47: { int *x=&args.values[0],*y=&args.values[1]; SELECT(*x,*y,0); func_ov002_022a8190(BASE,args.values[2]); MODE(5,5); return 1; }
 case 19: { int a=(int)args.values[0]; SELECT(a,13,0); MESSAGE(20,0); return 1; }
 case 21: { int a=(int)args.values[0],b=(int)args.values[1]; Entry *p=func_ov002_022a6324(BASE,a,b,0); b21=p->fa; Bits *pos=&b21; pos->d^=1; func_ov002_022a6480(BASE,pos); return 1; }
 case 16: { int a=(int)args.values[0]; I(data_ov002_022d17f0+a*0xcc,0xb4)=16; MESSAGE(21,a); return 1; }
 case 17: { int *x=&args.values[0],*y=&args.values[1]; Entry *p=func_ov002_022a6324(BASE,args.values[0],11,args.values[1]); if(p) { b17=p->fa; b17.d=1; p->fa=b17; p->f4=8; func_ov002_022a6c34((Obj *)BASE,*x,11,*y); } return 1; }
 case 18: { int *a=&args.values[0]; int *b=&args.values[1]; int flag; if(a[0]==data_ov002_022cd73c.player || *b) flag=1; else flag=0; func_ov002_0229e0bc((Obj *)(data_ov002_022d17f0+a[0]*0xcc),flag); return 1; }
 case 13: { int a=(int)args.values[0],b=(int)args.values[1]; func_ov002_022b3760((int *)GUI,a,b); return 1; }
 case 14: { int *a=&args.values[0]; int *b=&args.values[1]; unsigned int v=a[2]; unsigned char mode=(u16)v>>8; if(!(v&255)) { switch(mode) {case 0:mode=1;break;case 1:mode=2;break;case 2:case 3:mode=3;break;case 4:mode=0;break;} func_ov002_022b3784(GUI,a[0],*b,mode); } return 1; }
 case 2: { int *x=&args.values[0],*y=&args.values[1]; func_ov002_022b36f0((void *)GUI,data_ov002_022cd73c.player,*x==1?1:2); func_ov002_022b36f0((void *)GUI,data_ov002_022cd73c.player^1,*x==2?1:2); data_ov002_022d1af8.b=-1; data_ov002_022d1af8.a=-1; MESSAGE(27,*x); func_ov002_0229a68c(*x,*y); return 1; }
 case 32: { b32=*(Bits *)&args.values[0]; int card=args.values[1]; if(b32.b==13)b32.b=31; SELECT(b32.a,b32.b,b32.c); MODE(5,0); MESSAGE(5,0); SETCARD(card); if(func_0202e234(card)) { if(((Position *)&b32)->zone<16)func_0202bb40(card,1); } else func_0202bb40(card,1); if(((Position *)&b32)->side==data_ov002_022cd73c.player && func_ov002_0229a060(card))I(ROOT,0xcc)=1; return 1; }
 case 29: { int *a=&args.values[0]; int y=(unsigned char)a[1],z=(unsigned char)((u16)a[1]>>8); int card=data_ov002_022d0250[a[2]].value; SELECT(a[0],y,z); int side=a[0]; int slot=y, sub=z; SETPOS(commonDst,0,0,0); SETPOS(b29s,(u16)side,(unsigned char)slot,(unsigned char)sub); func_ov002_022b8430(MSG,b29s,commonDst); MESSAGE(10,0);SETCARD(card);return 1; }
 case 30: { int *a=&args.values[0]; int card=data_ov002_022d0250[a[2]].value;SELECT(a[0],a[1],0);MESSAGE(3,0);SETCARD(card);return 1; }
 case 28: { int a=(int)args.values[0],b=(int)args.values[1]; SELECT(a,b,0); MESSAGE(4,0); return 1; }
 case 34: { int a=args.values[0]; int x=(unsigned char)a,y=(unsigned char)((u16)a>>8),z,w=args.values[1]; z=(unsigned char)w; w=(unsigned char)((u16)w>>8); SELECT(x,y,0);MESSAGE(6,0);int x1=x,y1=y,z1=z,w1=w; SETPOS(b34d,(unsigned char)z1,(unsigned char)w1,0); SETPOS(b34s,(unsigned char)x1,(unsigned char)y1,0); func_ov002_022b8430(MSG,b34s,b34d);return 1; }
 case 33: { int a=(int)args.values[0],b=(int)args.values[1],c=(int)args.values[2]; SELECT(a,b,c);MESSAGE(8,0);return 1; }
 case 31: { int *a=&args.values[0]; int y=(unsigned char)a[1],z=(unsigned char)((u16)a[1]>>8); int card=data_ov002_022d0250[a[2]].value; SELECT(a[0],y,z); int side=a[0]; unsigned char slot=y, sub=z; SETPOS(commonDst,0,0,0); SETPOS(b31s,(u16)side,(unsigned char)slot,(unsigned char)sub); func_ov002_022b8430(MSG,b31s,commonDst); MESSAGE(9,0);SETCARD(card);return 1; }
 case 36: data_ov002_022d1a48.flag=1; data_ov002_022d1910.id=65535; BOARD.first=-1;BOARD.second=-1;return 1;
 case 35: { int *a=&args.values[0]; int card=data_ov002_022d0250[a[2]].value; SELECT((unsigned char)a[0],(unsigned char)((u16)a[0]>>8),0);MESSAGE(14,a[1]);SETCARD(card);return 1; }
 case 37: { unsigned int a=(unsigned)args.values[0]; int delta=(int)args.values[1]; int x=(unsigned char)a,y=(unsigned char)((u16)a>>8); int magnitude=delta>=0?delta:-delta;int sign=delta<0?1:0; int count=0,type=0;
  switch(H(data_ov002_022ce950,6)) { case 0:count=func_ov002_021b9e00(x,y);break;case 1:count=func_ov002_021b9e48(x,y);type=1;break;case 0x1513:count=func_ov002_021b9e90(x,y);type=2;break; }
  if(magnitude>=256)magnitude=255;if(count>=256)count=255;SELECT(x,y,0);MESSAGE(13,(u16)((unsigned char)magnitude|((unsigned char)sign<<8))|((unsigned)(u16)((unsigned char)count|((unsigned char)type<<8))<<16));return 1; }
 case 51: { int *a=&args.values[0]; u16 card=data_ov002_022d0250[a[2]].value; SELECT(a[0],a[1],0); MODE(5,3);MESSAGE(1,0);func_0202bb40(card,1);if(a[0]==data_ov002_022cd73c.player&&func_ov002_0229a060(card))I(ROOT,0xcc)=1;return 1; }
 case 52: { b52=*(Bits *)&args.values[0]; u16 card=data_ov002_022d0250[args.values[1]].value; int a=b52.a; SELECT(a,b52.b,0);MODE(5,4);MESSAGE(1,b52.d?1:2);func_0202bb40(card,1);if(a==data_ov002_022cd73c.player&&func_ov002_0229a060(card))I(ROOT,0xcc)=1;if(a==(data_ov002_022cd73c.player^1)) { if (card==0x19a3 || (unsigned int)card==0x19a4 || card==0x19a5) I(data_021040ac,0xbb8)=1; }return 1; }
 case 53: { int *a=&args.values[0];int card=data_ov002_022d0250[a[1]].value;MESSAGE(16,a[2]);SETCARD(card);return 1; }
 case 48: { int a=(int)args.values[0];MODE(6,a);return 1; }
 case 55: { int *a=&args.values[0]; unsigned int b=a[1],c=a[2]; MESSAGE(24,(u16)(int)(unsigned char)b|((unsigned)(u16)((unsigned char)((u16)b>>8)|((unsigned char)c<<8))<<16));return 1; }
 case 56: { int *a=&args.values[0];MESSAGE(23,a[2]);return 1; }
 case 57: { int *a=&args.values[0];MESSAGE(25,a[1]);return 1; }
 case 58: MESSAGE(17,0);return 1;
 case 59: { int *a=&args.values[0];unsigned int v=a[2];int val=(unsigned char)v; if((unsigned char)((u16)v>>8))val=5; MESSAGE(18,val);return 1; }
 case 60: MESSAGE(19,0);return 1;
 case 6: { int *a=&args.values[0];MESSAGE(15,0);SETCARD(a[0]);func_ov002_022aab4c(BASE,a[0]);return 1; }
 case 61: { int a=(int)args.values[0];int mode=-1; switch(a) {case 0:if(I(data_021040ac,0xbb4)>0){I(data_021040ac,0xbb4)=0;mode=7;}break;case 1:mode=8;break;case 2:mode=9;break;}if(mode>=0){if(I(ROOT,0xc8))func_ov002_0229a414(0);MODE(mode,0);} {int v=func_ov002_02299d34();I(ROOT,0xd8)=v;func_020373cc(v,1,0,-1);}return 1; }
 case 8: { int v=func_ov002_02299d34();I(ROOT,0xd8)=v;func_020373cc(v,1,0,-1);return 1; }
 default:return 0;
 }
}
