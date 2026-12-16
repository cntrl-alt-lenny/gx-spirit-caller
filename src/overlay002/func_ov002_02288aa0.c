typedef unsigned short u16;
struct Self { u16 f0; u16 b0:1; u16 pad:5; u16 kind:6; u16 rest:4; };
struct Slot { unsigned id:13; unsigned rest:19; };
struct Entry { unsigned id:13; unsigned rest:19; u16 pad, defense, shown; char tail[10]; };
struct Player { int life; char pad[44]; struct Entry cards[12]; struct Slot deck[60]; char tail[1624]; };
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
struct F02291214_Self;
extern int data_ov002_022cd3f4[];
extern struct Player data_ov002_022cf16c[];
struct Field { u16 value; char pad[18]; };
struct Rows { struct Field cards[12]; char pad[1912]; };
struct Count { unsigned value; char pad[2148]; };
extern struct Count data_ov002_022cf178[], data_ov002_022cf288[];
extern struct Rows data_ov002_022cf1a2[], data_ov002_022cf1a4[];
extern unsigned int func_0202b8a8(int id);
extern int func_0202b8f0(int unused0), func_0202e2c8(int unused0), func_0202eac8(int id), func_0202f9e8(int id), func_0203058c(int a);
extern int *func_ov002_021afb74(void);
extern int func_ov002_021b9ecc(int a,int b);
extern int func_ov002_021bae7c(int player,int id,int except);
extern int func_ov002_021bbd14(int self,int arg2);
extern int func_ov002_021bbf50(int arg0);
extern int func_ov002_021bc000(int player,int (*fn)(int));
extern int func_ov002_021bc0d4(int side,int x,int y);
extern int func_ov002_021bcf00(int a);
extern int func_ov002_021c1e44(Card021c1e44 *a0,int a1,int a2);
extern int func_ov002_021c3c50(int arg0,int arg1);
extern int func_ov002_021c8470(int a,int b),func_ov002_021c84a8(int a,int b);
/* This caller supplies only two arguments to the four-argument thunk. */
extern int func_ov002_021c84e0();
extern int func_ov002_02216004(unsigned short *p,unsigned short *out);
/* This dispatcher forwards the integer player to its handler. */
extern int func_ov002_022536e8(int self,int arg1,int arg2);
extern int func_ov002_022575c8(int a0,int a1,int a2);
extern int func_ov002_02257ab8(int a,int b);
extern int func_ov002_0227b0b8(int player,int count,int mode);
extern int func_ov002_0227da98(int arg0);
extern int func_ov002_022806a4(int a,int b,int c);
extern int func_ov002_02280980(int arg0);
extern int func_ov002_02280ad8(int player);
extern int func_ov002_02280b74(int a,int player,int skip,int attack,int defense);
extern int func_ov002_0228c460(int player);
/* The original also loads r1; the callee definition accepts only self. */
extern int func_ov002_02291214(struct F02291214_Self *self, struct Self *other);
#define LIFE(p) data_ov002_022cf16c[(p)&1].life
#define ID(p,i) data_ov002_022cf16c[(p)&1].cards[i].id
#define H(p,i,s) s[(p)&1].cards[i].value
int func_ov002_02288aa0(struct Self *self,struct Self *other) {
    int side, tpos, attack, player, defense, direct, pos, target;
    int i;
    u16 buf;
    u16 kind=(u16)(self->kind + 0xffee);
    if (kind <= 1) {
        side=self->b0;
        tpos=data_ov002_022cd3f4[8];
        player=data_ov002_022cd3f4[0];
        pos=data_ov002_022cd3f4[7];
        target=data_ov002_022cd3f4[1];
        direct=tpos>=5 ? 1:0;
        attack=func_ov002_021c8470(player,pos);
        defense=direct ? 0 :
            H(target,tpos,data_ov002_022cf1a2) ? func_ov002_021c84a8(target,tpos) :
            func_ov002_021c8470(target,tpos);
        switch(self->f0) {
        case 0x1254:
            if(func_ov002_02216004((u16 *)self,&buf)<0) return 0;
            if(func_ov002_021c1e44((Card021c1e44 *)self,buf&255,(buf>>8)&255)!=0) return 0;
            return player==1-self->b0;
        case 0x12e2: case 0x1402: case 0x143b: case 0x14f5: case 0x153f: case 0x1579: case 0x15f5: case 0x16e2: case 0x17fe: case 0x1a18: case 0x1b28:
            return player==1-self->b0;
        case 0x17b5:
            if(direct) { if(player==1-self->b0) return 1; }
            return 0;
        case 0x1575: {
            int n=func_ov002_021bcf00(1-self->b0);
            return n>=func_ov002_021bcf00(self->b0);
        }
        case 0x171a:
            if(player==1-self->b0) {
                int id=ID(player,pos);
                if((int)func_0202b8a8(id)>4 || func_0203058c(id)!=0) return 1;
                if(direct) { if(attack>=LIFE(side)) return 1; }
            }
            return 0;
        case 0x140a: {
            if(player==1-side && !direct) {
                if(attack>=defense) {
                    for(i=0;i<5;i++) {
                        if(i!=tpos && ID(side,i)!=0 && data_ov002_022cf16c[side&1].cards[i].defense==0) {
                            if(func_ov002_021c8470(side,i)>attack) return 1;
                        }
                    }
                }
            }
            return 0;
        }
        case 0x1420:
            if(player==1-side && !direct) {
                if(attack>=defense) {
                    if(attack>=LIFE(side)) return 0;
                    if(H(target,tpos,data_ov002_022cf1a4)==0) return 0;
                    return func_0202f9e8(ID(target,tpos))!=0;
                }
            }
            return 0;
        case 0x146b: {
            side=1-side;
            if(player==side && !direct) {
                if(attack>=defense) {
                    for(i=0;i<5;i++) {
                        if(i!=pos && ID(side,i)!=0 && data_ov002_022cf16c[side&1].cards[i].shown!=0) {
                            if(func_ov002_021c8470(side,i)<defense) return 1;
                        }
                    }
                }
            }
            return 0;
        }
        case 0x1316: case 0x1317: case 0x1381: case 0x13f9: case 0x1805: case 0x1908: case 0x1aac: case 0x1b2c:
            if(player==1-side) {
                if(!direct) { if(attack>=defense) return 1; }
                else {
                    if(attack>=LIFE(side)) return 1;
                    if(attack>=0x5dc) return 1;
                    func_ov002_021bc0d4(1-side,1,1);
                    return 1;
                }
                if(func_ov002_0228c460(side)!=0) return 1;
            }
            return 0;
        case 0x19ec:
            if(func_ov002_02291214((struct F02291214_Self *)self,other)==0) return 0;
            if(player==1-side) {
                if(direct) {
                    if(attack>=LIFE(side)) return 1;
                    if(attack>=2000) return 1;
                }
            }
        case 0x1907:
            if(player==1-side) return func_ov002_021bc0d4(1-side,0,1)>1;
            return 0;
        case 0x13fe:
            if(player==1-side) { if(func_0202e2c8(ID(player,pos))!=0) return 1; }
            return 0;
        case 0x195f:
            if(func_ov002_021bc000(side,func_0202eac8)==0) return 0;
        case 0x12c4:
            if(player==1-side) {
                if(direct) return 1;
                if(attack>=defense) return 1;
                if(other!=0) { if(1-side==other->b0) return 1; }
            }
            return 0;
        case 0x1404:
            if(player==1-side) {
                if(attack>=LIFE(1-side)) return 1;
                if(direct) { if(attack>=LIFE(side)) return 1; }
                if(attack<func_ov002_0227b0b8(1-side,pos,1)) return 0;
                if(attack>=1500) return 1;
                if(!direct) { if(attack>=defense) return 1; }
            }
            return 0;
        case 0x171e:
            if(player==1-side) {
                if(direct) return 1;
                if(attack>defense) { if(H(target,tpos,data_ov002_022cf1a2)==0) return 1; }
            }
            return 0;
        case 0x1930: {
            int damage;
            if(player==1-side) {
                damage=attack-defense;
                if(!direct) { if(H(target,tpos,data_ov002_022cf1a2)!=0) return 0; }
                if(damage>=LIFE(1-side)) return 1;
                if(damage>=LIFE(side)) return 1;
                if(damage>=1500) return 1;
            }
            return 0;
        }
        case 0x1380: case 0x176a:
            if(func_ov002_0227da98(side)==0) return 0;
        case 0x1103: case 0x1243: case 0x14b2: case 0x16a7:
            if(player==1-side) {
                if(direct) { if(attack>=LIFE(side)) return 1; }
                if(attack<func_ov002_0227b0b8(1-side,pos,1)) return 0;
                return 1;
            }
            return 0;
        case 0x140e:
            if(player==1-side) return func_ov002_021c84e0(player,pos)>=4;
            return 0;
        case 0x1766:
            if(player==1-side) {
                if(LIFE(side)>3000) {
                    if(func_ov002_0227b0b8(1-side,-1,0)<=3000) return 1;
                }
                return 0;
            }
            return 0;
        case 0x1538: case 0x1aa2:
            if(player==1-side) { if(direct) { if(attack>=LIFE(side)) return 1; } }
            return 0;
        case 0x137d:
            if(player==1-side) { if(direct) {
                if(func_ov002_021bbf50(self->b0)==0) {
                    if(LIFE(self->b0)<=attack) return 1;
                    func_ov002_022806a4(side,self->f0,0);
                    if(func_0202b8f0(((struct Slot *)func_ov002_021afb74())->id)>=attack) return 1;
                }
            } }
            return 0;
        case 0x12d2:
            if(func_ov002_021bae7c(1-side,0x1398,-1)!=0) return 0;
        case 0x1636: case 0x16a4: case 0x17b7:
            if(player==1-side) { if(direct) { if(func_ov002_021bbf50(self->b0)==0) return 1; } }
            return 0;
        case 0x1362:
            if(player==1-side && !direct) {
                int id=ID(target,tpos);
                if(func_ov002_022536e8(side,self->f0,0)<2) return 0;
                if(func_0202f9e8(id)!=0) return H(target,tpos,data_ov002_022cf1a4);
                if(attack>=defense) {
                    if(defense>=1800) return 1;
                    if(func_ov002_021bbd14(side,0x12f3)!=0) {
                        for(i=0;i<data_ov002_022cf178[self->b0&1].value;i++) {
                            switch(data_ov002_022cf16c[self->b0&1].deck[i].id) {
                            case 0x1386: case 0x1387: case 0x1388: case 0x13b5: case 0x154b: case 0x1905:
                                return 1;
                            }
                        }
                    }
                }
            }
            return 0;
        case 0x1231:
            if(player==1-side && !direct) { if(attack>=defense) { if(func_ov002_021bc0d4(side,1,0)!=0) return 1; } }
            return 0;
        case 0x1561: case 0x1852:
            if(player==1-side && !direct) {
                if(LIFE(self->b0)<=attack) return 0;
                if(attack<=defense) return 0;
                return func_ov002_021c3c50(self->b0,5)!=0;
            }
            return 0;
        case 0x1669: {
            int max;
            int opponent=1-side;
            if(func_ov002_021bc0d4(opponent,1,1)<2) return 0;
            max=func_ov002_02280b74(side,opponent,-1,1,0);
            return max<func_ov002_02280ad8(side);
        }
        case 0x1980:
            if(!direct && player==1-side) {
                if(func_ov002_022575c8((int)self,target,defense)==0) return 0;
                return attack>=1900;
            }
            break;
        case 0x17b3:
            if(player==1-side) {
                if(attack<defense) return 0;
                if(func_ov002_021bc0d4(1-side,1,1)>1) return 1;
            }
            break;
        case 0x19b5:
            if(!direct && player==1-side) {
                if(func_ov002_021b9ecc(target,tpos)!=0x18f6) return 0;
                if(func_ov002_022536e8(side,self->f0,0)!=0) {
                    if(attack<=2800) { if(attack>=defense) return 1; }
                    return 0;
                }
                return 0;
            }
            break;
        case 0x1a0e:
            if(player==1-side) {
                if((data_ov002_022cf288[(1-side)&1].value>>17&1)==0) return 0;
                if(func_ov002_02280980(side)<0) return 1;
            }
            break;
        case 0x14a6:
            if(player==1-side) { if(attack-500<=defense) return 1; }
            return 0;
        case 0x19b8:
            if(player==1-side && !direct) { if(attack>defense) return 1; }
            return 0;
        case 0x1b00:
            return func_ov002_02257ab8((int)self,1-self->b0)>0;
        case 0x1b1e:
            if(player==1-side) {
                if(func_ov002_021b9ecc(target,tpos)==0x194d && !direct) { if(attack>defense) return 1; }
            }
            return 0;
        }
    }
    return 0;
}
