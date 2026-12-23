typedef unsigned short u16;
struct G { int f0, other, flag; int pad[3]; int active, card, slot; };
struct S { char pad[0xd2c]; int reset, state; char p1[0x10]; int result; char p2[8]; int ready; char p3[0x10]; int cmd; char p4[0xc]; int x,y; };
struct B { unsigned unused:13; unsigned bit:1; unsigned rest:8; unsigned index:8; unsigned top:2; };
extern struct G data_ov002_022cd314;
extern struct S data_ov002_022d008c;
extern int data_ov002_022cd664[];
struct R { char pad[0x1f8]; int flag; char p[8]; int slot; };
extern struct R data_ov002_022cd444;
extern char data_ov002_022cf08c[], data_ov002_022d0d8c[];
extern int func_ov002_021ae3a4(int);
extern int func_ov002_021b2fcc(int,int,int);
extern int func_ov002_021b34bc(int,int);
extern int func_ov002_021b3dec(int,int,int);
extern int func_ov002_021b9dec(int,int);
extern int func_ov002_021babc8(int,int,int);
extern int func_ov002_021bad9c(int,int,int);
extern int func_ov002_021bb83c(int);
extern int func_ov002_021bf1b4(int,int,int,int,int);
extern int func_ov002_021bfe20(int,int);
extern int func_ov002_021c023c(int,int);
extern int func_ov002_021c026c(int,int,int);
extern int func_ov002_021c1c48(int,int,int);
extern void func_ov002_021d46ac(u16,u16,u16,u16);
extern void func_ov002_021d5a90(int,int,int,int);
extern void func_ov002_021df53c(int,int,int);
extern void func_ov002_021df590(int,int);
extern void func_ov002_021e267c(int,int,int,int);
extern void func_ov002_02259204(int);
extern void func_ov002_0225923c(int);
extern int func_ov002_02259ff8(int);
extern int func_ov002_0225a26c(int,int);
extern void func_ov002_0225a434(int,int);
extern int func_ov002_0225b200(int,int,int);
extern int func_ov002_02266270(int);
extern int func_ov002_02266568(void);
extern void func_ov002_0226af44(int,int,int);
extern void func_ov002_0226afa4(int,int);
extern int func_ov002_02285ce0(int,int,int,int);
extern void func_ov002_0229acd0(int,int,int,int);
#define G data_ov002_022cd314
#define S data_ov002_022d008c
int func_ov002_0225b250(int a) {
    int other = 1-a;
    int st;
    int n;
    int t;
    G.other=other;
    st=S.state;
    switch(st) {
    case 0:
        if(G.active) {
            if(func_ov002_0225a26c(a,G.card)==0) S.result=1;
            else if(data_ov002_022cd664[a]==1) S.result=func_ov002_02285ce0(a,G.card,0,0);
            else func_ov002_021ae3a4(0xdf);
            S.state++;
            return 0;
        }
        S.state=st+1;
    case 1:
        if(G.active && S.result==0) { func_ov002_0225a434(a,G.card); return 0; }
        if(func_ov002_021c023c(a,G.card)!=0) { G.flag=1; S.state=5; return 0; }
        if(func_ov002_02266568()!=0) {
            other=func_ov002_02266270(other);
            func_ov002_021e267c(a,0x151e,4,0);
            if(other>=0) { G.slot=other; S.state=5; return 0; }
            S.reset=1; S.state=0; return 0;
        }
        if(func_ov002_021c1c48(a,G.card,1)==0 && func_ov002_021b34bc(other,0x1318)>0) {
            func_ov002_021df590(other,0x1318);
            if(func_ov002_021b34bc(other,0x1318)==1) {
                for(n=0;n<5;n++) if(func_ov002_021b2fcc(other,n,0x1318)!=0) break;
                G.slot=n; S.state=5; return 0;
            }
            S.state=3; return 0;
        }
        switch(func_ov002_021c026c(a,G.card,1)) {
        case 2: G.flag=1; S.state=5; return 0;
        case 1:
            if(func_ov002_021bfe20(a,G.card)!=0) {
                if(func_ov002_021bad9c(other,0x139c,-1)!=0) {
                    func_ov002_021df590(other,0x139c);
                    func_ov002_0226afa4(other,0x139c); S.state=10; return 0;
                }
                if(func_ov002_021bb83c(0x1443)!=0) {
                    t=func_ov002_021babc8(1,10,0x1443);
                    {struct B *b=(struct B *)(data_ov002_022cf08c+(t&1)*0x868+0xf8);
                    func_ov002_021df53c(t,10,b->index*2+b->bit);}
                    func_ov002_0226afa4(other,0x139c); S.state=10; return 0;
                }
                if(func_ov002_021b3dec(other,11,0x177a)!=0) {
                    func_ov002_0226afa4(other,0x139c); S.state=10; return 0;
                }
            } else { G.flag=1; S.state=5; return 0; }
            if(data_ov002_022cd664[a]==1) S.result=1;
            else func_ov002_021ae3a4(0xe1);
            S.state=2; return 0;
        default: S.state=3; return 0;
        }
    case 2:
        if(S.result!=0) { G.flag=1; S.state=5; return 0; }
        S.state=st+1;
    case 3:
        if(func_ov002_021bfe20(a,G.card)>=2) {
            if(func_ov002_021bad9c(other,0x139c,-1)!=0) {
                func_ov002_021df590(other,0x139c);
                func_ov002_0226af44(other,0x139c,G.card); S.state=11; return 0;
            }
            if(func_ov002_021bb83c(0x1443)!=0) {
                t=func_ov002_021babc8(1,10,0x1443);
                {struct B *b=(struct B *)(data_ov002_022cf08c+(t&1)*0x868+0xf8);
                func_ov002_021df53c(t,10,b->index*2+b->bit);}
                func_ov002_0226af44(other,0x139c,G.card); S.state=11; return 0;
            }
            if(func_ov002_021b3dec(other,11,0x177a)!=0) {
                func_ov002_0226af44(other,0x139c,G.card); S.state=11; return 0;
            }
        }
        if(data_ov002_022cd664[a]==1) {
            if(G.active) t=func_ov002_0225a26c(a,G.card);
            else t=func_ov002_02259ff8(a);
            if(func_ov002_02285ce0(a,G.card,1,t==0)!=0) {
                G.flag=data_ov002_022cd444.flag;
                G.slot=data_ov002_022cd444.slot;
                S.state=5; return 0;
            }
            func_ov002_0225a434(a,G.card); return 0;
        }
        func_ov002_0229acd0(10,0,0,0);
        for(n=0;n<=4;n++) {
            if(func_ov002_021bf1b4(a,G.card,other,n,1)!=0) {
                func_ov002_0229acd0(7,other,n,0); break;
            }
        }
        if(G.active && func_ov002_0225a26c(a,G.card)==0 && func_ov002_021c026c(a,G.card,1)!=1)
            func_ov002_0225923c((int)func_ov002_0225b200);
        else func_ov002_02259204((int)func_ov002_0225b200);
        S.state++; return 0;
    case 4:
        if(S.ready) {
            if(S.cmd==11) { G.slot=S.x+S.y; S.state=st+1; return 0; }
            S.state=st-1;
        } else {
            if(G.active) { S.state=0; return 0; }
            func_ov002_0225a434(a,G.card);
        }
        return 0;
    case 5:
        func_ov002_021d5a90(other,11,0x177a,1);
        if(G.flag) {
            func_ov002_021d46ac((u16)((a?0x8000:0)|0x1a),(u16)G.card,1,0);
            G.slot=5;
            t=func_ov002_021b9dec(a,G.card);
            if((t==0x1a41 || t==0x1aaf) && func_ov002_021c023c(a,G.card)==0 && func_ov002_021c026c(a,G.card,1)!=0 && func_ov002_021c026c(a,G.card,0)==0)
                func_ov002_021e267c(a,(u16)func_ov002_021b9dec(a,G.card),4,0);
            return 1;
        }
        func_ov002_021d46ac((u16)((a?0x8000:0)|0x19),(u16)G.card,(u16)G.slot,(u16)G.other);
        return 1;
    case 10:
        if(*(u16 *)(data_ov002_022d0d8c+0xb0)!=0) { G.flag=1; S.state=5; return 0; }
        func_ov002_0226af44(other,0x139c,G.card); S.state++; return 0;
    case 11:
        G.slot=(*(u16 *)(data_ov002_022d0d8c+0xb0)>>8)&0xff;
        S.state=5; return 0;
    }
    return 1;
}

