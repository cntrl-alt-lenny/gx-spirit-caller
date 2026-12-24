typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 player:1, kind:5, extra:8, a:1, b:1; } Packed;
typedef struct { u16 f0,f2; Packed f4; u16 f6; char pad[0x804]; int active,state; } State;
extern State data_ov002_022ce870;
extern char data_ov002_022cf08c[];
extern int data_ov002_022cf088;
extern char data_ov002_022cf1a8[];
extern char data_ov002_022d008c[];
extern int data_ov002_022cd65c[];
extern unsigned int func_0202b824(int id);
extern void func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b1e40(int,int,int,int,int);
extern void func_ov002_021b90e4(int *dst,const int *src);
extern void func_ov002_021b9288(int,int,int *,int);
extern int func_ov002_021b99c8(u32 a,u32 b);
extern void func_ov002_021ba924(int player,int kind,int extra);
extern int func_ov002_021babc8(int,int,int);
extern void func_ov002_021c9aa0(int,int,int,int);
extern int func_ov002_0229acd0(int,int,int,int);
extern int func_ov002_0229c6e8(int arg);
static inline u16 pair(int lo,int hi) { return (unsigned char)lo | ((unsigned char)hi << 8); }
static inline int word(u16 hi,u16 lo) { return lo | (hi << 16); }
void func_ov002_021d2564(void) {
    int player,card,kind,id,flag,index;
    Packed input,p,q;
    int i,j;
    player = (data_ov002_022ce870.f0 & 0x8000) ? 1:0;
    input = data_ov002_022ce870.f4;
    id = data_ov002_022ce870.f6;
    card = data_ov002_022ce870.f2;
    kind = input.kind;
    flag = input.a;
    index = func_ov002_021b99c8(player,id);
    switch(data_ov002_022ce870.state) {
    case 0:
        func_ov002_0229acd0(0x44,player,card,flag);
        data_ov002_022ce870.state++;
        break;
    case 1:
        if(func_ov002_0229c6e8(0x44)) return;
        func_ov002_021b90e4(&data_ov002_022cf088,(int *)(data_ov002_022cf08c+(player&1)*0x868+0x120+index*4));
        p.player = (u16)player;
        p.kind = 11;
        p.extra = (u16)index;
        p.b = 0;
        p.a = (u16)flag;
        q.player = (u16)player;
        q.kind = (u16)kind;
        q.extra = 0;
        q.b = 0;
        q.a = (u16)flag;
        func_ov002_021ba924(p.player,p.kind,p.extra);
        func_ov002_021b9288(player,kind,&data_ov002_022cf088,flag);
        if(flag) func_ov002_021c9aa0(player,kind,1,1);
        func_ov002_0229acd0(0x18,word((u16)(flag ? 3:4),(u16)id),*(u16 *)&p,*(u16 *)&q);
        data_ov002_022ce870.state++;
        break;
    case 2:
        if(!flag) {
            if(*(int *)(data_ov002_022d008c+0xcf8)==2)
                *(int *)(data_ov002_022cf1a8+(*(int *)(data_ov002_022d008c+0xcec)&1)*0x868) |= 0x100000;
            if(func_0202b824(card)==0x16) {
                for(i=0;i<2;i++) {
                    for(j=5;j<10;j++) {
                        if(func_ov002_021babc8(i,j,0x1390))
                            func_ov002_021b1e40(player,kind,8,pair(i,j),0);
                    }
                }
            }
            func_ov002_0229acd0(0x1c,player,kind,0);
            if(player==data_ov002_022cd65c[1]) func_ov002_021b0b24(0x1d,1);
        } else {
            if(func_0202b824(card)==0x17) func_ov002_021b1e40(player,11,1,0x198a,1);
            func_ov002_0229acd0(0x43,player,card,2);
        }
        data_ov002_022ce870.state++;
        break;
    case 3:
        if(func_ov002_0229c6e8(0x1c)) return;
        if(func_ov002_0229c6e8(0x43)) return;
        data_ov002_022ce870.active=0;
        return;
    }
}


