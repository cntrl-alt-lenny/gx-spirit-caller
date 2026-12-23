#include "../game/ov002_duel.h"

typedef struct { int life, count, prev, state; char pad[0x20]; Ov002Slot cards[11]; char tail[0x75c]; } Player;

extern u32 data_ov002_022cdb98[];

extern int data_ov002_022cd65c[];
extern int func_ov002_021aea20(char *dst, int max, char **srcp);
extern int func_ov002_021aeb24(char *line);
extern void func_ov002_021d46ac(u16 a0,u16 a1,u16 a2,u16 a3);
extern int func_ov002_0229acd0(int command,...);
void func_ov002_021af4c0(char *src, ...) {
    char buf[0x100];
    Ov002Node *e;
    int side, i;
    int j;
    unsigned n;
    data_ov002_022cf08c.players[0].lifePoints=8000;
    data_ov002_022cf08c.players[1].lifePoints=8000;
    data_ov002_022cf08c.players[0].nextIndex=1;
    data_ov002_022cf08c.players[1].nextIndex=1;
    func_ov002_021d46ac(1,0,0,0);
    while (func_ov002_021aea20(buf,0x100,&src)) {
        if (func_ov002_021aeb24(buf)) break;
    }
    data_ov002_022cf08c.players[0].lastIndex=data_ov002_022cf08c.players[0].nextIndex-1;
    data_ov002_022cf08c.players[1].lastIndex=data_ov002_022cf08c.players[1].nextIndex-1;
    for(side=0;side<2;side++) {
        Ov002Slot *c = data_ov002_022cf08c.players[side&1].slots;
        Player *p=(Player *)&data_ov002_022cf08c.players[side&1];
        for(i=0;i<=10;i++) {

            int id=c->card.id;
            if(id) {
                c->card.id=0;

                int cmd=(side?0x8000:0)|0x44;
                int index=(u8)i;

                func_ov002_021d46ac((u16)cmd,index,(u16)id,(u16)(p->cards[0].active+p->cards[0].value*10));
                if(p->cards[0].counter) func_ov002_021d46ac((side?0x8000:0)|0x3a,(u16)index,(u16)p->cards[0].counter,(u16)(p->cards[0].counter>>16));
            }
            c++;
            p=(Player *)((char *)p+0x14);
        }
    }
    for(j=0,n=data_ov002_022cdb98[3];(unsigned)j<n;) {
        e=&data_ov002_022cf08c.nodes[j+1];
        int cmd=(e->value&0xff?0x8000:0)|0x36;
        int value=(u8)(e->value>>8)|((u8)e->kind<<8);
        func_ov002_021d46ac((u16)cmd,(u16)value,e->pair,0);
        n=data_ov002_022cdb98[3];
        e->kind=0;
        j++;
    }
    side=data_ov002_022cd65c[4];
    data_ov002_022cdb98[3]=0;
    data_ov002_022cf08c.turnPlayer=side;
    func_ov002_021d46ac((data_ov002_022cd65c[4]?0x8000:0)|0x55,0,(u16)data_ov002_022cf08c.players[data_ov002_022cd65c[4]&1].handCount,0);
    side=1-data_ov002_022cf08c.turnPlayer;
    func_ov002_021d46ac((side?0x8000:0)|0x55,0,(u16)data_ov002_022cf08c.players[side&1].handCount,0);
    data_ov002_022cf08c.players[0].handCount=0;
    data_ov002_022cf08c.players[1].handCount=0;
    if(data_ov002_022cf08c.duelKind==3) {
        func_ov002_021d46ac((u16)((data_ov002_022cf08c.phase+11)|(data_ov002_022cd65c[1]?0x8000:0)),0,0,0);
        data_ov002_022cf08c.phase=7;
        func_ov002_021d46ac(0x66,0,5,0);
    }
    func_ov002_0229acd0(13,0,data_ov002_022cf08c.players[0].lifePoints,0);
    func_ov002_0229acd0(13,1,data_ov002_022cf08c.players[1].lifePoints,0);
    func_ov002_0229acd0(20,0,13,0);
    func_ov002_0229acd0(20,1,13,0);
    func_ov002_0229acd0(20,0,12,0);
    func_ov002_0229acd0(20,1,12,0);
    func_ov002_0229acd0(20,0,14,0);
    func_ov002_0229acd0(20,1,14,0);
    func_ov002_0229acd0(20,0,15,0);
    func_ov002_0229acd0(20,1,15,0);
}
