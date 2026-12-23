typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u32 id:13; u32 flags:19; u16 pad0,a,b,pad1; u32 extra; u32 pad; } Card;
typedef struct { int life, count, prev, state; char pad[0x20]; Card cards[11]; char tail[0x75c]; } Player;
extern Player data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern u32 data_ov002_022cdb98[];
typedef struct { u16 id; u16 flags:4; u16 other:12; u16 player,pad; } Entry;
extern Entry data_ov002_022d0570[];
extern int data_ov002_022cd65c[];
extern struct {char pad[0xcec]; int side; char pad2[8]; int mode; char pad3[8]; int phase;} data_ov002_022d008c;
extern int func_ov002_021aea20(char *dst, int max, char **srcp);
extern int func_ov002_021aeb24(char *line);
extern void func_ov002_021d46ac(u16 a0,u16 a1,u16 a2,u16 a3);
extern int func_ov002_0229acd0(int command,...);
void func_ov002_021af4c0(char *src, ...) {
    char buf[0x100];
    Entry *e;
    int side, i;
    int j;
    unsigned n;
    data_ov002_022cf08c[0].life=8000;
    data_ov002_022cf08c[1].life=8000;
    data_ov002_022cf08c[0].count=1;
    data_ov002_022cf08c[1].count=1;
    func_ov002_021d46ac(1,0,0,0);
    while (func_ov002_021aea20(buf,0x100,&src)) {
        if (func_ov002_021aeb24(buf)) break;
    }
    data_ov002_022cf08c[0].prev=data_ov002_022cf08c[0].count-1;
    data_ov002_022cf08c[1].prev=data_ov002_022cf08c[1].count-1;
    for(side=0;side<2;side++) {
        Card *c=&data_ov002_022cf08c[side&1].cards[0];
        Player *p=&data_ov002_022cf08c[side&1];
        for(i=0;i<=10;i++) {

            int id=c->id;
            if(id) {
                c->id=0;

                int cmd=(side?0x8000:0)|0x44;
                int index=(u8)i;
                
                func_ov002_021d46ac((u16)cmd,index,(u16)id,(u16)(p->cards[0].b+p->cards[0].a*10));
                if(p->cards[0].extra) func_ov002_021d46ac((side?0x8000:0)|0x3a,(u16)index,(u16)p->cards[0].extra,(u16)(p->cards[0].extra>>16));
            }
            c++;
            p=(Player *)((char *)p+0x14);
        }
    }
    for(j=0,n=data_ov002_022cdb98[3];(unsigned)j<n;) {
        e=&data_ov002_022d0570[j+1];
        int cmd=(e->player&0xff?0x8000:0)|0x36;
        int value=(u8)(e->player>>8)|((u8)e->flags<<8);
        func_ov002_021d46ac((u16)cmd,(u16)value,e->id,0);
        n=data_ov002_022cdb98[3];
        e->flags=0;
        j++;
    }
    side=data_ov002_022cd65c[4];
    data_ov002_022cdb98[3]=0;
    data_ov002_022d008c.side=side;
    func_ov002_021d46ac((data_ov002_022cd65c[4]?0x8000:0)|0x55,0,(u16)*(int *)(data_ov002_022cf098+(data_ov002_022cd65c[4]&1)*0x868),0);
    side=1-data_ov002_022d008c.side;
    func_ov002_021d46ac((side?0x8000:0)|0x55,0,(u16)*(int *)(data_ov002_022cf098+(side&1)*0x868),0);
    data_ov002_022cf08c[0].state=0;
    data_ov002_022cf08c[1].state=0;
    if(data_ov002_022d008c.phase==3) {
        func_ov002_021d46ac((u16)((data_ov002_022d008c.mode+11)|(data_ov002_022cd65c[1]?0x8000:0)),0,0,0);
        data_ov002_022d008c.mode=7;
        func_ov002_021d46ac(0x66,0,5,0);
    }
    func_ov002_0229acd0(13,0,data_ov002_022cf08c[0].life,0);
    func_ov002_0229acd0(13,1,data_ov002_022cf08c[1].life,0);
    func_ov002_0229acd0(20,0,13,0);
    func_ov002_0229acd0(20,1,13,0);
    func_ov002_0229acd0(20,0,12,0);
    func_ov002_0229acd0(20,1,12,0);
    func_ov002_0229acd0(20,0,14,0);
    func_ov002_0229acd0(20,1,14,0);
    func_ov002_0229acd0(20,0,15,0);
    func_ov002_0229acd0(20,1,15,0);
}
