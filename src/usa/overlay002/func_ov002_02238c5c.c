typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Card { u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1; u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15; } Card;
struct Entry { u32 id:13; u32 rest:19; };
struct State { char pad[0x5a8]; int state; };
struct Info { char pad[0xb0]; u16 slot; };
extern struct State data_ov002_022ce1a8;
extern struct Info data_ov002_022d0d8c;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern int func_0202b8fc(int unused0);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021c3afc(int idx);
extern int func_ov002_021c8390(int a, int b);
extern int func_ov002_021df728(Card *card, int side, int amount);
extern void func_ov002_021e2460(int self, int a, int b, int c);
extern int func_ov002_021e26d0(int self_thing, int arg1);
/* Original supplies no argument to the unused-argument counter helpers. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern void func_ov002_0226aea4(int arg0, int arg1, int arg2);
int func_ov002_02238c5c(Card *p) {
    int i, slot, value;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (*(int *)(data_ov002_022cf098 + ((1-p->side)&1)*0x868) == 0) return 0;
        if (func_ov002_021c3afc(1-p->side) == 0) {
            func_ov002_021e26d0(1-p->side, 1);
            return 0x6e;
        }
        func_ov002_0226aea4(p->side, p->id, 1);
        return 0x7f;
    case 0x7f:
        slot = data_ov002_022d0d8c.slot;
        value = func_0202b8fc(((struct Entry *)(data_ov002_022cf08c + ((1-p->side)&1)*0x868 + 0x120))[slot].id);
        if (value != 0xffff) {
            for (i=0; i<=4; i++) {
                char *row = data_ov002_022cf08c + (p->side&1)*0x868 + i*0x14;
                if (((struct Entry *)(row+0x30))->id != 0 && *(u16 *)(row+0x38) != 0) {
                    if (func_ov002_021c8390(p->side, i) >= value) {
                        func_ov002_021e2a4c();
                        func_ov002_021e2460(1-p->side, slot, (int)(data_ov002_022cf08c + ((1-p->side)&1)*0x868 + 0x120 + slot*4), 1);
                        func_ov002_021df728(p, 1-p->side, 0x1f4);
                        func_ov002_021e2b6c();
                        return 0;
                    }
                }
            }
        }
        func_ov002_021df728(p, p->side, 0x1f4);
        return 0;
    case 0x6e:
        func_ov002_021ae320(p->side, 0x11);
        return 0x64;
    case 0x64:
        func_ov002_021e26d0(1-p->side, 0);
        return 0;
    }
    return 0;
}

