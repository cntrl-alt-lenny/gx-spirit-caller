typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 player:1, slot:4, pad:1, mode:2, id:15, rest:9; } Selection;
typedef struct { u32 player:1, slot:4, rest:27; } Location;
typedef struct { u32 low:8, middle:8, high:8, last:8; } Step;
typedef struct { Selection sel; u16 flags; unsigned char pad6[2]; unsigned char count; unsigned char pad9[15]; Step step; } Control;
typedef struct { u32 id:13, bit:1, pad:8, code:8, top:2; char tail[16]; } Card;
typedef struct { u32 id:9, player:1, slot:4, flag14:1, flag15:1, flag16:1, flag17:1, type:2, rest:12; } Packet;
typedef union { Packet f; struct { unsigned long id:9, rest:23; } key; u32 value; } Message;
extern Control data_ov002_022cd300;
extern Step data_ov002_022cd318;
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a2[];
extern struct { char pad[0xcec]; int index; } data_ov002_022d016c;
extern int func_0202f9e8(int);
extern int func_ov002_021baca8(int,int,int);
extern int func_ov002_021bad58(int,int);
extern int func_ov002_021bae7c(int,int,int);
extern int func_ov002_021bb068(int);
/* This caller supplies r0-r1 only, while the C thunk has four parameters. */
extern int func_ov002_021c84e0();
extern int func_ov002_021c93cc(int,int,int);
extern void func_ov002_021d479c(u16,u16,u16,u16);
extern int func_ov002_021de480(int,int,int,int);
extern void func_ov002_021df680(int,int);
extern void func_ov002_021e2d94(int,int,int,int);
extern int func_ov002_021e30b4(int,int,int);
extern int func_ov002_021fd81c(u32,u16,int);
extern int func_ov002_021fe3d4(void);
extern void func_ov002_0225406c(int,int);
extern int func_ov002_022768b4(int);
#define CARD(p,s) (((Card *)(data_ov002_022cf16c + ((p)&1)*0x868 + 0x30))[s])
#define EVENT(p,s,id) ((((u32)(p)<<31)&0x80000000) | 0xe200000 | (((u32)(s)<<16)&0x1f0000) | (u16)(id))
int func_ov002_02277e4c(void) {
    Control *c=&data_ov002_022cd300;
    Message m;
    int i, j;
    u32 event;
    switch(c->step.low) {
    case 0:
        func_ov002_021d479c((c->sel.player ? 0x8000 : 0)|0x60, c->sel.id, 0, 4);
        if (*(u16 *)(data_ov002_022cf1a2+(c->sel.player&1)*0x868+c->sel.slot*0x14)) {
            func_ov002_021d479c((c->sel.player?0x8000:0)|0x34,(u16)c->sel.slot,1,1);
            data_ov002_022cd300.step.last=1;
        } else {
            func_ov002_021d479c((c->sel.player?0x8000:0)|0x35,(u16)c->sel.slot,1,2);
            data_ov002_022cd300.step.last=0;
        }
        data_ov002_022cd318.low++;
        return 0;
    case 1:
        func_ov002_021d479c((c->sel.player?0x8000:0)|0x2c,c->sel.id,c->sel.slot,1);
        data_ov002_022cd318.low++;
        return 0;
    case 2:
        if(func_ov002_021c84e0(c->sel.player,c->sel.slot)<3 && func_ov002_021bb068(0x1255)>0) {
            func_ov002_021df680(-1,0x1255);
            func_ov002_021de480(c->sel.player,c->sel.slot,func_ov002_021bae7c(1-c->sel.player,0x1255,-1)>0,c->sel.id);
            return 1;
        }
        data_ov002_022cd318.low++;
        return 0;
    case 3: case 4: case 5: case 6: case 7:
        return func_ov002_022768b4(0x20);
    case 8:
        if(CARD(c->sel.player,c->sel.slot).id==0) return 1;
        func_ov002_021d479c((c->sel.player?0x8000:0)|0x45,(u16)c->sel.slot,data_ov002_022cd300.flags,c->count);
        data_ov002_022cd318.low++;
        return 0;
    case 9:
        if(func_ov002_021fe3d4()!=0) return 0;
        func_ov002_021e2d94(c->sel.player,c->sel.slot,0x15,1);
        func_ov002_0225406c(c->sel.player,c->sel.slot);
        for(i=0;i<5;i++) {
            if(i!=c->sel.slot && func_ov002_021baca8(c->sel.player,i,0x18b6)) {
                func_ov002_021e30b4(EVENT(c->sel.player,i,0x18b6),(u16)(CARD(c->sel.player,i).code*2+CARD(c->sel.player,i).bit),0);
            }
        }
        if(func_ov002_021c93cc(c->sel.player,c->sel.slot,5)) {
            for(j=0;j<2;j++) {
                int k=0;
                int player=data_ov002_022d016c.index^j;
                Card *card=&CARD(player,0);
                for(;k<5;k++,card++) {
                    if(player==c->sel.player && k==c->sel.slot) continue;
                    if(func_ov002_021baca8(player,k,0x19f0)) {
                        func_ov002_021e30b4(EVENT(player,k,0x19f0),(u16)(card->code*2+card->bit),0);
                    }
                }
            }
        }
        if(func_ov002_021bad58(c->sel.player,c->sel.slot)) {
            m.value=(m.value & ~0x200u) | ((c->sel.player & 1) << 9);
            m.f.slot=c->sel.slot;

            m.f.flag15=1;
            m.f.flag14=c->sel.mode & 1;
            m.f.id=CARD(c->sel.player,c->sel.slot).code*2+CARD(c->sel.player,c->sel.slot).bit;

            m.f.flag16=0;
            m.f.flag17=(data_ov002_022cd300.flags&1)>0;
            m.f.type=0;
            switch(c->sel.id) {
            case 0x1005:
                if(data_ov002_022cd300.step.last==0) break;
            case 0x119a: case 0x120e: case 0x128a: case 0x1293: case 0x12b4: case 0x1334: case 0x1341:
            case 0x152a: case 0x152b: case 0x152e: case 0x1533:
            case 0x16bc: case 0x16fa: case 0x16fd: case 0x170c: case 0x186e: case 0x18ba: case 0x18bb: case 0x1900: case 0x19c6: case 0x19f1: case 0x1a9f:
                func_ov002_021e30b4(EVENT(((Location *)c)->player,((Location *)c)->slot,c->sel.id),(u16)m.f.id,m.value);
                break;
            }
            if(func_0202f9e8(c->sel.id)) {
                event=EVENT(((Location *)c)->player,((Location *)c)->slot,c->sel.id);
                if(func_ov002_021fd81c(event,(u16)m.f.id,m.value)) {
                    func_ov002_021d479c((c->sel.player?0x8000:0)|0x61,c->sel.id,0,0);
                    func_ov002_021e30b4(event,(u16)m.key.id,m.value);
                }
            }
        }
        data_ov002_022cd318.low++;
        return 0;
    }
    return 1;
}
