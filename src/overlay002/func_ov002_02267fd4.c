typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Card { u32 id:13; u32 flag:1; u32 mid:8; u32 high:8; u32 tail:2; };
struct Global { char pad[0xcec]; int player; char gap[0x30]; u32 state; u32 row, slot; char gap2[0x18]; int result; char gap3[0x28]; int a,b,c; };
struct Entry { struct Card card; u32 pad; u16 active, pad2; u32 pad3, flags; };
struct Player { int life, p4, p8, count; char pad[32]; struct Entry cards[10]; char tail[1904]; };
struct Flags { char pad[0x488]; int flag; };
struct Node { u16 id;
    union {
        struct { u16 kind:4, count:4, rest:8; } state;
        struct { u16 kind:4, flag:1, turns:3, rest:8; } timer;
    } bits;
    u16 value, next; };
extern struct Global data_ov002_022d016c;
extern struct Flags data_ov002_022ce288;
extern struct Player data_ov002_022cf16c[];
#define P(n) data_ov002_022cf16c[(n)&1]
#define E(n,i) P(n).cards[i]
extern char data_ov002_022cf288[], data_ov002_022cf1ac[], data_ov002_022cf1a4[], data_ov002_022cf282[];
extern struct Node data_ov002_022d0650[];
extern int data_ov002_022cd744[];
extern int (*data_ov002_022c84c4[])(int);
extern int (*data_ov002_022c84d4[])(int);
extern int func_0202b100(int);
extern int func_0202e234(int);
extern void func_ov002_021ae400(int,int);
extern int func_ov002_021ae484(int);
extern int func_ov002_021b31b8(int,int,int,int);
extern int func_ov002_021b3ecc(int,int,int);
extern int func_ov002_021b4098(int,int,int);
extern int func_ov002_021b4120(int,int,int);
extern int func_ov002_021b947c(int);
extern int func_ov002_021b9bd4(int,int);
extern int func_ov002_021b9d34(int,int);
extern int func_ov002_021b9ecc(int,int);
extern int func_ov002_021bb068(int);
extern int func_ov002_021bcd80(int,int);
extern int func_ov002_021c24f8(int);
extern void func_ov002_021d479c(u16,u16,u16,u16);
extern int func_ov002_021d9144(int,int,int);
extern void func_ov002_021d91e0(int,int,int);
extern int func_ov002_021de480(int,int,int,int);
extern void func_ov002_021deb28(int,int);
extern void func_ov002_021df62c(int,int,int);
extern void func_ov002_021df6d4(int,int);
extern void func_ov002_021df780(int,int);
extern int func_ov002_021df938(int,int,int,int);
extern void func_ov002_021e28b4(int);
/* Neither call sets the unused first parameter in this routine. */
extern void func_ov002_021e2b3c();
extern void func_ov002_021e2c5c();
extern void func_ov002_02244fe4(int,u32);
extern void func_ov002_02253d2c(int,int,int);
extern void func_ov002_02253ea4(int,int);
extern void func_ov002_02255ac8(int,int,int);
extern void func_ov002_022592ec(int);
extern int func_ov002_022593f4(void);
extern int func_ov002_02267df4(int);
extern int func_ov002_02267f40(int,int,int);
extern int func_ov002_02267f90(int,int,int);
extern int func_ov002_02280980(int);
/* This formatter accepts either a string pointer or a small text ID. */
extern void func_ov002_0229ce5c(char *,const char *,const char *);
extern void func_ov002_0229cf10(char *,const char *,int);
#define SELF (*(struct Player *)((char *)data_ov002_022cf16c+(player&1)*0x868))
#define G data_ov002_022d016c
int func_ov002_02267fd4(void) {
    int id, remove;
    int slot;
    int player=G.player;
    unsigned skip=1;
    int marked=(*(u32 *)(data_ov002_022cf288+(player&1)*0x868)>>24)&1;
    u32 i;
    char msg3[0x100], msg2[0x100], msg1[0x100], msg0[0x100];
    if (!marked && func_ov002_021b4098(player,11,0x137e)==0) skip=0;
    switch (G.state) {
    case 0:
        if(skip) {
            if(!marked) func_ov002_021ae400(player,0x134);
            G.state=200;
            return 0;
        }
        func_ov002_021d479c((u16)((player?0x8000:0)|13),0,0,0);
        G.state++;
        G.row=0;
        G.slot=0;
        return 0;
    case 1:
        for(i=0;i<4;i++) if(!data_ov002_022c84c4[i](player)) return 0;
        while(G.row<0x43) {
            if(!data_ov002_022c84d4[G.row](player)) return 0;
            G.slot=0;
            G.row++;
        }
        G.state++;
        return 0;
    case 2:
        func_ov002_02244fe4(2,0);
        data_ov002_022ce288.flag=0;
        G.state++;
        return 0;
    case 3:
        if(data_ov002_022ce288.flag) {G.state--;return 0;}
        for(i=0;i<4;i++) if(!data_ov002_022c84c4[i](player)) return 0;
        G.state=100;
        return 0;
    case 100:
        G.row=0; G.slot=0; G.state++;
    case 101: {
        while(G.row<2) {
            for(;G.slot<10;G.slot++) {
                slot=G.slot;
                int row=G.row;
                int who=player^row;
                struct Player *other=&P(player^row);
                if(other->cards[slot].card.id && other->cards[slot].active) {
                    id=func_ov002_021b9ecc(who,slot);
                    remove=0;
                    if(func_0202e234(id)) { if(slot<5) { /* monster slot */ } else continue; }
                    else { if(slot<5) continue; }
                    {
                        switch(id) {
                        case 0x1358: case 0x144a:
                            if(who==player) {
                                func_ov002_021df62c(player,slot,SELF.cards[slot].card.high*2+SELF.cards[slot].card.flag);
                                if(func_ov002_021bcd80(player,(u16)((u8)player|((u8)slot<<8)))>0) {G.state=120;return 0;}
                                remove=1;
                            }
                            break;
                        case 0x134a: case 0x1360: case 0x1381: case 0x13f4: case 0x13f9: case 0x151a: case 0x1639:
                            if(who==player) {
                                func_ov002_021df62c(player,slot,SELF.cards[slot].card.high*2+SELF.cards[slot].card.flag);
                                if(SELF.life<=func_ov002_02267df4(id)) remove=1;
                                else {G.state=110;return 0;}
                            }
                            break;
                        case 0x161b:
                            func_ov002_021df62c((player^row),slot,other->cards[slot].card.high*2+other->cards[slot].card.flag);
                            if(!func_ov002_021c24f8((player^row))) remove=1;
                            else {G.state=130;return 0;}
                            break;
                        }
                        if(remove) func_ov002_021de480((player^row),slot,0,0);
                    }
                }
            }
            G.slot=0;
            G.row++;
        }
        G.state++;
        return 0;
    }
    case 102: {
        for(;G.slot<10;G.slot++) {
            slot=G.slot;
            int id,remove;
            if(SELF.cards[slot].card.id && SELF.cards[slot].active) {
                id=func_ov002_021b9ecc(player,slot);
                remove=0;
                if(func_0202e234(id)) { if(slot<5) { /* monster slot */ } else continue; }
                else { if(slot<5) continue; }
                {
                    switch(id) {
                    case 0x168c: case 0x168d: case 0x168e: case 0x168f: case 0x1690: case 0x1691: case 0x1692:
                        if(!func_ov002_021bb068(0x169f)) {
                            int cost;
                            func_ov002_021df62c(player,slot,SELF.cards[slot].card.high*2+SELF.cards[slot].card.flag);
                            if(SELF.life<func_ov002_02267df4(id)) remove=1;
                            else {
                                cost=func_ov002_02267df4(id);
                                func_ov002_021df780(player,cost);
                                if(func_ov002_021b31b8(player,G.slot,0x16a2,player) && P((1-player)).life>=cost) func_ov002_021df780((1-player),cost);
                                if(func_ov002_021b31b8(player,G.slot,0x16a2,(1-player)) && SELF.life>=cost*2) func_ov002_021df780(player,cost);
                            }
                        }
                        break;
                    case 0x1afc:
                        func_ov002_021df62c(player,slot,SELF.cards[slot].card.high*2+SELF.cards[slot].card.flag);
                        if(SELF.life<func_ov002_02267df4(id)) remove=1;
                        else func_ov002_021df780(player,func_ov002_02267df4(id));
                        break;
                    }
                    if(remove) {
                        func_ov002_021de480(player,slot,0,0);
                        G.slot++;return 0;
                    }
                }
            }
        }
        G.state=150;return 0;
    }
    case 110: {
        int id=func_ov002_021b9ecc(player,G.slot);
        if(data_ov002_022cd744[player]==1) {
            G.result=1;
            switch(id) {
            case 0x1381: G.result=SELF.life>0x1770;break;
            case 0x1360: G.result=func_ov002_02280980(player)<=0;break;
            case 0x1639: G.result=func_ov002_02280980(player)<0;break;
            }
            {
                u32 flags=*(u32 *)(data_ov002_022cf1ac+(player&1)*0x868+G.slot*20);
                int active=*(u16 *)(data_ov002_022cf1a4+(player&1)*0x868+G.slot*20);
                if(!(active & ~((flags>>6)&1) & ~(((flags>>1)|(flags>>2))&1))) G.result=0;
            }
        } else {
            func_ov002_0229ce5c(msg2,(const char *)0xe8,(const char *)func_0202b100(id));
            func_ov002_0229cf10(msg3,msg2,func_ov002_02267df4(id));
            func_ov002_021ae484((int)msg3);
        }
        G.state++;return 0;
    }
    case 111:
        if(G.result) func_ov002_021df780(player,func_ov002_02267df4(func_ov002_021b9ecc(player,G.slot)));
        else func_ov002_021de480(player,G.slot,0,0);
        G.slot++;G.state=101;return 0;
    case 120:
        if(data_ov002_022cd744[player]==1) {G.result=0;G.state++;return 0;}
        func_ov002_0229ce5c(msg1,(const char *)0xe9,(const char *)func_0202b100(func_ov002_021b9ecc(player,G.slot)));
        func_ov002_021ae484((int)msg1);
        G.state++;return 0;
    case 121:
        if(G.result) {G.state++;func_ov002_022592ec((int)func_ov002_02267f40);return 0;}
        func_ov002_021de480(player,G.slot,0,0);
        G.slot++;G.state=101;return 0;
    case 122:
        if(func_ov002_022593f4()) {
            func_ov002_021deb28(G.a,G.b+G.c);
            G.slot++;G.state=101;return 0;
        }
        G.state=120;return 0;
    case 130: {
        int who=player^G.row;
        if(data_ov002_022cd744[who]==1) {G.result=0;G.state++;return 0;}
        func_ov002_0229ce5c(msg0,(const char *)0xdb,(const char *)func_0202b100(func_ov002_021b9ecc(who,G.slot)));
        func_ov002_021ae484((int)msg0);
        G.state++;return 0;
    }
    case 131:
        if(G.result) {G.state++;func_ov002_022592ec((int)func_ov002_02267f90);return 0;}
        func_ov002_021de480(player^G.row,G.slot,0,0);
        G.slot++;G.state=101;return 0;
    case 132:
        if(func_ov002_022593f4()) {
            func_ov002_021d91e0(G.a,G.b+G.c,-1);
            G.slot++;G.state=101;return 0;
        }
        G.state=130;return 0;
    case 150: G.state=200;return 0;
    case 200: {
        for(slot=0;slot<5;slot++) {
            int id=E(player,slot).card.id;
            if(id && E(player,slot).active) {
                switch(id) {
                case 0xff9:func_ov002_02253d2c(player,slot,skip);break;
                case 0x14ac:func_ov002_02255ac8(player,slot,skip);break;
                }
            }
        }
        func_ov002_02253ea4(player,skip);
        for(slot=5;slot<10;slot++) {
            if(E(player,slot).card.id && E(player,slot).active && func_ov002_021b9d34(player,slot)) {
                switch(E(player,slot).card.id) {
                case 0x130d:case 0x131a:case 0x180f:
                    func_ov002_021d9144(player,slot,1);break;
                case 0x159c:
                    func_ov002_021d9144(player,slot,1);
                    if(!skip && !((E(player,slot).flags>>6)&1) && func_ov002_021b9bd4(player,slot)+1==2) {
                        int pair=func_ov002_021b4120(player,slot,0x159c);
                        func_ov002_021df62c(player,slot,E(player,slot).card.high*2+E(player,slot).card.flag);
                        func_ov002_021de480(player,slot,0,0);
                        func_ov002_021d479c(0x3f,(u16)((pair&1)|0x1e|(((u32)pair&0x3ff)<<6)),(u16)((player&1)|0x16|((P(player).count&0x3ff)<<6)),0);
                    }
                    break;
                case 0x15a0:
                    func_ov002_021d9144(player,slot,1);
                    if(!skip && !((E(player,slot).flags>>6)&1)) {
                        int n=func_ov002_021b9bd4(player,slot);
                        func_ov002_021df62c(player,slot,E(player,slot).card.high*2+E(player,slot).card.flag);
                        func_ov002_021e2b3c();
                        n=200<<n;
                        func_ov002_021df938(player,n,0,0x15a0);
                        func_ov002_021df938(1-player,n,1,0x15a0);
                        func_ov002_021e2c5c();
                    }
                    break;
                case 0x15ee:func_ov002_021d9144(player,slot,1);break;
                case 0x17a1:case 0x187c:
                    func_ov002_021d9144(player,slot,1);
                    if(!skip && func_ov002_021b9bd4(player,slot)+1==2) {
                        func_ov002_021df62c(player,slot,E(player,slot).card.high*2+E(player,slot).card.flag);
                        func_ov002_021de480(player,slot,0,0);
                    }
                    break;
                case 0x1aa9:
                    func_ov002_021d9144(player,slot,1);
                    if(!skip && func_ov002_021b9bd4(player,slot)+1==3) {
                        func_ov002_021df62c(player,slot,E(player,slot).card.high*2+E(player,slot).card.flag);
                        func_ov002_021de480(player,slot,0,E(player,slot).card.id);
                    }
                    break;
                case 0x1a7e:if(skip)func_ov002_021d9144(player,slot,1);break;
                }
            }
        }
        if(func_ov002_021b3ecc(player,11,0x12c8)) {
            int next=*(u16 *)(data_ov002_022cf282+(player&1)*0x868);
            if(next) {
                do {
                    struct Node *node=data_ov002_022d0650+next;
                    next=node->next;
                    if(node->bits.timer.kind==1 && node->id==0x12c8) {
                        int turns=4-node->bits.timer.turns;
                        func_ov002_021d479c((u16)((player?0x8000:0)|0x3b),0x12c8,1,turns);
                        if(!skip && node->bits.state.count==0) {
                            int value=node->value;
                            int pair=func_ov002_021b947c(value);
                            if(((u8)((u16)pair>>8))==15) {
                                func_ov002_021df6d4(player,0x12c8);
                                func_ov002_021d479c(0x3f,(u16)(((u8)pair&1)|0x1e|(((u32)value&0x3ff)<<6)),(u16)((player&1)|0x16|((SELF.count&0x3ff)<<6)),0);
                            }
                        }
                    }
                }while(next);
            }
        }
        if(func_ov002_021b3ecc(player,11,0x1811)) {
            int next=*(u16 *)(data_ov002_022cf282+(player&1)*0x868);
            if(next) {
                do {
                    struct Node *node=data_ov002_022d0650+next;
                    next=node->next;
                    if(node->bits.timer.kind==1 && node->id==0x1811) {
                        int turns=2-node->bits.timer.turns;
                        func_ov002_021d479c((u16)((player?0x8000:0)|0x3b),0x1811,1,turns);
                        if(!skip && node->bits.state.count==0) {
                            int value=node->value;
                            int pair=func_ov002_021b947c(value);
                            if(((u8)((u16)pair>>8))==15) {
                                func_ov002_021df6d4(player,0x1811);
                                func_ov002_021d479c(0x3f,(u16)(((u8)pair&1)|0x1e|(((u32)value&0x3ff)<<6)),(u16)((player&1)|0x16|((SELF.count&0x3ff)<<6)),0);
                                func_ov002_021e28b4(player);
                            }
                        }
                    }
                }while(next);
            }
        }
        G.state++;return 0;
    }
    default:return 1;
    }
}
