typedef unsigned int u32;
typedef unsigned short u16;
struct Player { int f0,f4,f8,fc,id; int pad[8]; int f34; };
struct Pending { u32 amount; int side,slot,first,second; };
struct Globals { int side,other,flag,fc,f10,active,f18,slot,slot2,saved,f28; struct Player players[2]; struct Pending pending[2]; };
struct State { char p[0xcec]; int side; char q[0x3c]; int reset; u32 step; };
struct Row { u32 id:13, bit:1, pad:8, value:8, top:2; char tail[16]; };
union Pair { u16 h[2]; u32 packed; };
struct Event { u32 amount:9,side:1,slot:4,flag:1,b:1,a:1,c:1,rest:14; };
extern struct Globals gOv002_Battle;
extern struct State data_ov002_022d008c;
extern struct Player gOv002_BattleSides[];
struct Field { char pad[0x30]; struct Row cards[11]; char tail[0x75c]; };
extern struct Field data_ov002_022cf08c[];
extern char data_ov002_022cf0cc[],data_ov002_022cf0c4[],data_ov002_022cf0c2[];
extern char data_ov002_022cd348[],data_ov002_022cd35c[],data_ov002_022cd360[],data_ov002_022cd36c[];
extern int Card_GetFlipKind(int);
extern int Ov002_HaveBattleParticipantsChanged(void);
extern void func_ov002_021ab784(int a);
extern void func_ov002_021ae310(int a);
extern int func_ov002_021b3414(int,int,int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_AddPlayerEffect(int,int,int,int);
extern int func_ov002_021e2fc4(int,int,int);
extern void func_ov002_02244efc(int,u32);
#define G gOv002_Battle
#define S data_ov002_022d008c
#define FLAGS(p,i) (*(u32 *)(data_ov002_022cf0cc+((p)&1)*0x868+(i)*20))
#define HP(p,i) (*(u16 *)(data_ov002_022cf0c4+((p)&1)*0x868+(i)*20))
#define ROW(p,i) (&data_ov002_022cf08c[(p)&1].cards[i])
#define PACK(p,i,c) (((((u32)(p)<<31)&0x80000000)|0x1a200000)|(((i)<<16)&0x1f0000)|(u16)(c))
int Ov002_ResolveDamageCalculation(int side) {
    int offset=side*0x38;
    int offset2=(1-side)*0x38;
    struct Player *p = (struct Player *)((char *)gOv002_BattleSides+offset);
    struct Player *q = (struct Player *)((char *)gOv002_BattleSides+offset2);
    int other = G.other;
    union Pair pair; u16 amounts[2]; struct Event event;
    switch(S.step) {
    case 0:
        if(Ov002_HaveBattleParticipantsChanged()) { S.step=10; return 0; }
        func_ov002_021ab784(0);
        switch(p->id) {
        case 0x1643: case 0x1983:
            Ov002_QueueAddSlotEffect(side,G.slot,(u16)p->id,2,0); break;
        case 0x1837: case 0x1913: case 0x1962: case 0x19bf:
            Ov002_QueueAddSlotEffect(side,G.slot,(u16)p->id,4,0); break;
        case 0x182c:
            if(G.flag==0 && side!=other) {
                u32 flags=FLAGS(side,G.slot);
                u16 hp=HP(side,G.slot);
                if(hp & ~((flags>>6)&1) & ~(((flags>>1)|(flags>>2))&1)) {
                    Ov002_QueueCardActivation(side,G.slot,p->fc);
                    Ov002_QueueAddSlotEffect(other,G.slot2,(u16)p->id,(u16)(((unsigned char)((other!=S.side)+2)<<4)|2),0);
                }
            }
            break;
        case 0x19c7:
            Ov002_AddPlayerEffect(side,(u16)p->id,4,(u16)p->fc); break;
        }
        if(Ov002_SlotHasEffect(side,11,0x1512)) Ov002_QueueAddSlotEffect(side,G.slot,0x1512,2,0);
        S.step++; return 0;
    case 1:
        if(G.flag==0) {
            switch(q->id) {
            case 0x1643: case 0x1983:
                Ov002_QueueAddSlotEffect(other,G.slot2,(u16)q->id,2,0); break;
            case 0x1749:
                if(*(u16 *)(data_ov002_022cf0c2+(other&1)*0x868+G.slot2*20)!=0)
                    Ov002_QueueAddSlotEffect(side,G.slot,(u16)q->id,1,0);
                break;
            case 0x1837: case 0x1913: case 0x1962: case 0x19bf:
                Ov002_QueueAddSlotEffect(other,G.slot2,(u16)q->id,4,0); break;
            case 0x182c:
                if(side!=other) {
                    u32 flags=FLAGS(other,G.slot2);
                    u16 hp=HP(other,G.slot2);
                    if(hp & ~((flags>>6)&1) & ~(((flags>>1)|(flags>>2))&1)) {
                        Ov002_QueueCardActivation(other,G.slot2,q->fc);
                        Ov002_QueueAddSlotEffect(side,G.slot,(u16)q->id,(u16)(((unsigned char)((side!=S.side)+2)<<4)|2),0);
                    }
                }
                break;
            case 0x19c7:
                Ov002_AddPlayerEffect(other,(u16)q->id,4,(u16)q->fc); break;
            }
            if(Ov002_SlotHasEffect(side,11,0x1512)) Ov002_QueueAddSlotEffect(other,G.slot2,0x1512,2,0);
        }
        switch(G.flag) { case 0: switch(q->id) { case 0x129a: if(q->f8==0 && side!=other) {
            struct Row *r=ROW(other,G.slot2);
            func_ov002_021e2fc4((((u32)other<<31)&0x80000000)|0x200000|((G.slot2<<16)&0x1f0000)|(u16)q->id,(u16)(r->value*2+r->bit),0);
        }
        break; } break; }
        S.step++; return 0;
    case 2:
        if(Ov002_HaveBattleParticipantsChanged()) { S.reset=11; S.step=0; return 0; }
        Ov002_QueueCommand((u16)((G.side?0x8000:0)|0x16),(u16)*(int *)((char *)&G+0x3c),(u16)*(int *)((char *)&G+0x74),0);
        func_ov002_021ab784(2);
        if(G.active==0) {
            pair.h[0]=*(int *)(data_ov002_022cd35c+offset);
            pair.h[1]=*(int *)(data_ov002_022cd348+offset2)?*(int *)(data_ov002_022cd360+offset2):*(int *)(data_ov002_022cd35c+offset2);
            if(G.flag==0) {
                if(p->id==0x13aa || p->id==0x14cc || p->id==0x152d)
                    func_ov002_021e2fc4(PACK(side,G.slot,p->id),(u16)p->fc,pair.packed);
                if(q->id==0x13aa || q->id==0x14cc)
                    func_ov002_021e2fc4(PACK(other,G.slot2,q->id),(u16)q->fc,pair.packed);
            }
            func_ov002_02244efc(13,pair.packed);
        }
        S.step++; return 0;
    case 3:
        if(Ov002_HaveBattleParticipantsChanged()) { S.reset=11; S.step=0; return 0; }
        func_ov002_021ab784(1);
        S.step++; return 0;
    case 4:
        func_ov002_021ae310(1);
        S.step++; return 0;
    case 5: {
        int i,j;

        for(i=0;i<2;i++) {
            amounts[i]=0;
            for(j=0;j<2;j++) {
                if(G.pending[j].first==G.players[i].f0 && G.pending[j].second==G.players[i].f4 && G.pending[j].amount!=0) {
                    amounts[i]=G.pending[j].amount>0xffff ? 0xffff : G.pending[j].amount;
                }
            }
        }
        {
            int has2=amounts[1]!=0;
            int has1=amounts[0]!=0;
            u16 cmd=(G.side?0x8000:0)|0x17;
            unsigned char a=(*(int *)((char *)&G+0x34)&1)|((*(int *)((char *)&G+0x58)&1)<<1)|(has1<<2);
            unsigned char b=(*(int *)((char *)&G+0x6c)&1)|((*(int *)((char *)&G+0x90)&1)<<1)|(has2<<2);
            Ov002_QueueCommand(cmd,amounts[0],amounts[1],(u16)(a|(b<<8)));
        }
        S.step++; return 0;
    }
    case 6: {
        int i,j;
        if(*(int *)(data_ov002_022cd36c+G.side*0x38)!=0) {
            switch(p->id) {
            case 0x13ad: case 0x13b0: case 0x13b4: case 0x1a94:
                Ov002_QueueAddSlotEffect(other,G.slot2,(u16)p->id,4,0); break;
            case 0x1a95:
                for(i=0;i<2;i++) for(j=0;j<=10;j++)
                    if(func_ov002_021b3414(i,j,G.side,G.slot))
                        Ov002_QueueAddSlotEffect(i,j,(u16)p->id,4,(u16)p->fc);
                break;
            }
        }
        if(*(int *)(data_ov002_022cd36c+(1-G.side)*0x38)!=0) {
            switch(q->id) {
            case 0x13ad: case 0x13b0: case 0x13b4: case 0x1a94:
                Ov002_QueueAddSlotEffect(side,G.slot,(u16)q->id,4,0); break;
            case 0x1a95:
                for(i=0;i<2;i++) for(j=0;j<=10;j++)
                    if(func_ov002_021b3414(i,j,G.other,G.slot2))
                        Ov002_QueueAddSlotEffect(i,j,(u16)q->id,4,(u16)q->fc);
                break;
            }
        }
        if(*(int *)(data_ov002_022cd36c+G.side*0x38)!=0)
            Ov002_QueueCommand((u16)((G.side?0x8000:0)|0x21),(u16)G.slot,0,0);
        if(*(int *)(data_ov002_022cd36c+(1-G.side)*0x38)!=0)
            Ov002_QueueCommand((u16)((G.other?0x8000:0)|0x21),(u16)G.slot2,1,0);
        return 1;
    }
    case 10:
        if(G.saved!=0 && Card_GetFlipKind(G.saved)) {
            event.amount=q->fc;
            event.side=other;
            event.slot=q->f4;
            event.b=1;
            event.flag=q->f8;
            event.a=0;
            event.c=0;
            func_ov002_021e2fc4(((((u32)other<<31)&0x80000000)|0x2a200000)|((G.slot2<<16)&0x1f0000)|(u16)q->id,(u16)q->fc,*(u32 *)&event);
        }
        S.reset=11; S.step=0; return 0;
    default: return 1;
    }
}
