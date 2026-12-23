typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 player:1, kind:5, extra:8, a:1, b:1; } Packed;
typedef struct { u16 f0,f2; Packed f4; u16 f6; char pad[0x804]; int active,state; } State;
typedef struct { char pad[0x120]; int cards[0x1d2]; } Player;
typedef struct { u32 flags; char pad[0x864]; } Flags;
extern State data_ov002_022ce870;
extern Player data_ov002_022cf08c[];
extern int data_ov002_022cf088;
extern Flags data_ov002_022cf1a8[];
extern char data_ov002_022d008c[];
extern int data_ov002_022cd65c[];
extern int func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b1e40(int,int,int,int,int);
extern int func_ov002_021b3d48(int,int,int);
extern int func_ov002_021b3dec(int,int,int);
extern void func_ov002_021b90e4(int *dst,const int *src);
extern void func_ov002_021b9174(int,int,int *,int,int);
extern int func_ov002_021b99c8(u32 a,u32 b);
extern void func_ov002_021ba924(int player,int kind,int extra);
extern void func_ov002_021c9aa0(int,int,int,int);
extern int func_ov002_0229acd0(int,int,int,int);
extern int func_ov002_0229c6e8(int arg);
static inline int word(u16 hi,u16 lo) { return lo | (hi << 16); }
void func_ov002_021d21e0(void) {
 int player,card,id,kind,flag,index,side,bit;
 Packed input,p,q;
 player=(data_ov002_022ce870.f0 & 0x8000)?1:0;
 input=data_ov002_022ce870.f4;
 id=data_ov002_022ce870.f6 >> 1;
 bit=data_ov002_022ce870.f6 & 1;
 card=data_ov002_022ce870.f2;
 kind=input.kind;
 flag=input.a;
 side=input.b;
 index=func_ov002_021b99c8(player,id);
 switch(data_ov002_022ce870.state) {
 case 0:
 func_ov002_0229acd0(0x44,player,card,flag);
 data_ov002_022ce870.state++;
 break;
 case 1:
 if(func_ov002_0229c6e8(0x44)) return;
 func_ov002_021b90e4(&data_ov002_022cf088,&data_ov002_022cf08c[player&1].cards[index]);
 p.player=(u16)player;
 p.kind=11;
 p.extra=(u16)index;
 p.b=0;
 p.a=(u16)flag;
 q.player=(u16)player;
 q.kind=(u16)kind;
 q.extra=0;
 q.b=(u16)side;
 q.a=(u16)flag;
 func_ov002_021ba924(p.player,p.kind,p.extra);
 func_ov002_021b9174(player,kind,&data_ov002_022cf088,side,flag);
 if(flag) func_ov002_021c9aa0(player,kind,2,1);
 func_ov002_0229acd0(0x18,word((u16)(flag?1:4),(u16)id),*(u16 *)&p,*(u16 *)&q);
 data_ov002_022ce870.state++;
 break;
 case 2:
 if(func_ov002_021b3dec(player,11,0x15c7)) {
 int value=func_ov002_021b3d48(player,11,0x15c7);
 func_ov002_021b1e40(player,kind,1,0x15c7,value);
 }
 if(bit) data_ov002_022cf1a8[player&1].flags |= 0x20000;
 if(*(int *)(data_ov002_022d008c+0xcf8)==2)
 data_ov002_022cf1a8[*(int *)(data_ov002_022d008c+0xcec)&1].flags |= 0x100000;
 if(!flag) {
 if(player==data_ov002_022cd65c[1]) {
 func_ov002_021b0b24(0x15,1);
 func_ov002_021b0b24(0x1c,1);
 }
 func_ov002_0229acd0(0x1c,player,kind,side);
 }
 data_ov002_022ce870.state++;
 break;
 case 3:
 if(func_ov002_0229c6e8(0x1c)==0) data_ov002_022ce870.active=0;
 break;
 }
}

