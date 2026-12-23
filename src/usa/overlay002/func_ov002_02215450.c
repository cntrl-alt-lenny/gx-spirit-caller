typedef unsigned short u16;
struct node { u16 id; u16 side:1, rest:15; u16 a:2, skip:1, b:13; u16 f6; u16 arr8[5]; u16 f18; };
struct State { char pad[0x5a8]; int state; };
struct Card { unsigned int id:13, rest:19; };
struct Player { char pad[0x120]; struct Card first[80]; struct Card second[80]; struct Card third[306]; };
struct Count { int count; char pad[0x864]; };
extern struct State data_ov002_022ce1a8;
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf098[], data_ov002_022cf09c[], data_ov002_022cf0a4[];
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_0202df24(int a, int b);
extern int func_0202e274(int unused0);
extern int func_0202e2a4(int unused0);
extern void *func_ov002_021c9310(int player, int kind, int extra);
/* The original passes a player index, rather than a self pointer. */
extern void func_ov002_021e2460(int self, int a, int b, int c);
extern void func_ov002_021e2480(int a, int b, int c);
extern void func_ov002_021e24c0(int a, int b, int c);
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_021e2a2c(int arg0);
int func_ov002_02215450(struct node *p) {
    int side = (unsigned char)func_ov002_0223dda4(p,0);
    int card = p->arr8[2];
    if (p->skip) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_0202e2a4(card)) return 0;
    case 0x7f: {
        int i;
        for (i=data_ov002_022cf098[side&1].count-1; (int)i>=0; i--) {
            if (func_0202df24(data_ov002_022cf08c[side&1].first[i].id,card)) {
                void *v = func_ov002_021c9310(side,11,i);
                func_ov002_021e2460(side,i,(int)v,side != p->side);
            }
        }
        return 0x7e;
    }
    case 0x7e: {
        struct Card *entry;
        unsigned int i;
        i=data_ov002_022cf09c[side&1].count-1;
        if ((int)i>=0) {
        entry=&data_ov002_022cf08c[side&1].second[i];
        do {
            if (func_0202df24(entry->id,card))
                func_ov002_021e2480(side,i,side != p->side);
            entry--;
        } while ((int)--i>=0);
        }
        for (i=data_ov002_022cf0a4[side&1].count-1; (int)i>=0; i--) {
            if (func_0202df24(data_ov002_022cf08c[side&1].third[i].id,card))
                func_ov002_021e24c0(side,i,side != p->side);
        }
        return 0x7d;
    }
    case 0x7d:
        if (!func_0202e274(card)) {
            func_ov002_021e2a2c(15);
            func_ov002_021e277c(side);
        }
        return 0x78;
    }
    return 0;
}




