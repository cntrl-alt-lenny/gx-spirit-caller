#include "../game/ov002_selection.h"

/* The two events below match only when they read the place through a type of its own. */
typedef struct { u32 player:1, slot:4, rest:27; } Location;
typedef struct { u32 low:8, middle:8, high:8, last:8; } Step;
typedef struct { u32 id:13, bit:1, pad:8, code:8, top:2; char tail[16]; } Card;
typedef struct { u32 id:9, player:1, slot:4, flag14:1, flag15:1, flag16:1, flag17:1, type:2, rest:12; } Packet;
typedef union { Packet f; struct { unsigned long id:9, rest:23; } key; u32 value; } Message;
extern Step data_ov002_022cd238;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c2[];
extern struct { char pad[0xcec]; int index; } data_ov002_022d008c;
extern int func_0202f994(int);
extern int func_ov002_021babc8(int,int,int);
extern int func_ov002_021bac78(int,int);
extern int func_ov002_021bad9c(int,int,int);
extern int func_ov002_021baf88(int);
extern int func_ov002_021c8400(int player, int slot);
extern int func_ov002_021c92ec(int,int,int);
extern void func_ov002_021d46ac(u16,u16,u16,u16);
extern int func_ov002_021de390(int,int,int,int);
extern void func_ov002_021df590(int,int);
extern void func_ov002_021e2ca4(int,int,int,int);
extern int func_ov002_021e2fc4(int,int,int);
extern int func_ov002_021fd72c(u32,u16,int);
extern int func_ov002_021fe2e4(void);
extern void func_ov002_02253f84(int,int);
extern int func_ov002_022767c4(int);
#define CARD(p,s) (((Card *)(data_ov002_022cf08c + ((p)&1)*0x868 + 0x30))[s])
#define EVENT(p,s,id) ((((u32)(p)<<31)&0x80000000) | 0xe200000 | (((u32)(s)<<16)&0x1f0000) | (u16)(id))
int func_ov002_02277d5c(void) {
    Ov002Selection *c=&data_ov002_022cd220;
    Message m;
    int i, j;
    u32 event;
    switch(c->phase) {
    case 0:
        func_ov002_021d46ac((c->player ? 0x8000 : 0)|0x60, c->card, 0, 4);
        if (*(u16 *)(data_ov002_022cf0c2+(c->player&1)*0x868+c->slot*0x14)) {
            func_ov002_021d46ac((c->player?0x8000:0)|0x34,(u16)c->slot,1,1);
            data_ov002_022cd220.part3=1;
        } else {
            func_ov002_021d46ac((c->player?0x8000:0)|0x35,(u16)c->slot,1,2);
            data_ov002_022cd220.part3=0;
        }
        data_ov002_022cd238.low++;
        return 0;
    case 1:
        func_ov002_021d46ac((c->player?0x8000:0)|0x2c,c->card,c->slot,1);
        data_ov002_022cd238.low++;
        return 0;
    case 2:
        if(func_ov002_021c8400(c->player,c->slot)<3 && func_ov002_021baf88(0x1255)>0) {
            func_ov002_021df590(-1,0x1255);
            func_ov002_021de390(c->player,c->slot,func_ov002_021bad9c(1-c->player,0x1255,-1)>0,c->card);
            return 1;
        }
        data_ov002_022cd238.low++;
        return 0;
    case 3: case 4: case 5: case 6: case 7:
        return func_ov002_022767c4(0x20);
    case 8:
        if(CARD(c->player,c->slot).id==0) return 1;
        func_ov002_021d46ac((c->player?0x8000:0)|0x45,(u16)c->slot,data_ov002_022cd220.flags,c->count);
        data_ov002_022cd238.low++;
        return 0;
    case 9:
        if(func_ov002_021fe2e4()!=0) return 0;
        func_ov002_021e2ca4(c->player,c->slot,0x15,1);
        func_ov002_02253f84(c->player,c->slot);
        for(i=0;i<5;i++) {
            if(i!=c->slot && func_ov002_021babc8(c->player,i,0x18b6)) {
                func_ov002_021e2fc4(EVENT(c->player,i,0x18b6),(u16)(CARD(c->player,i).code*2+CARD(c->player,i).bit),0);
            }
        }
        if(func_ov002_021c92ec(c->player,c->slot,5)) {
            for(j=0;j<2;j++) {
                int k=0;
                int player=data_ov002_022d008c.index^j;
                Card *card=&CARD(player,0);
                for(;k<5;k++,card++) {
                    if(player==c->player && k==c->slot) continue;
                    if(func_ov002_021babc8(player,k,0x19f0)) {
                        func_ov002_021e2fc4(EVENT(player,k,0x19f0),(u16)(card->code*2+card->bit),0);
                    }
                }
            }
        }
        if(func_ov002_021bac78(c->player,c->slot)) {
            m.value=(m.value & ~0x200u) | ((c->player & 1) << 9);
            m.f.slot=c->slot;

            m.f.flag15=1;
            m.f.flag14=c->mode & 1;
            m.f.id=CARD(c->player,c->slot).code*2+CARD(c->player,c->slot).bit;

            m.f.flag16=0;
            m.f.flag17=(data_ov002_022cd220.flags&1)>0;
            m.f.type=0;
            switch(c->card) {
            case 0x1005:
                if(data_ov002_022cd220.part3==0) break;
            case 0x119a: case 0x120e: case 0x128a: case 0x1293: case 0x12b4: case 0x1334: case 0x1341:
            case 0x152a: case 0x152b: case 0x152e: case 0x1533:
            case 0x16bc: case 0x16fa: case 0x16fd: case 0x170c: case 0x186e: case 0x18ba: case 0x18bb: case 0x1900: case 0x19c6: case 0x19f1: case 0x1a9f:
                func_ov002_021e2fc4(EVENT(((Location *)c)->player,((Location *)c)->slot,c->card),(u16)m.f.id,m.value);
                break;
            }
            if(func_0202f994(c->card)) {
                event=EVENT(((Location *)c)->player,((Location *)c)->slot,c->card);
                if(func_ov002_021fd72c(event,(u16)m.f.id,m.value)) {
                    func_ov002_021d46ac((c->player?0x8000:0)|0x61,c->card,0,0);
                    func_ov002_021e2fc4(event,(u16)m.key.id,m.value);
                }
            }
        }
        data_ov002_022cd238.low++;
        return 0;
    }
    return 1;
}
