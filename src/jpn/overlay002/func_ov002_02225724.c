typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 id; u16 bit:1; u16 rest:15; };
struct Card { u32 id:13; u32 bit:1; u32 rest:18; };
struct State { char pad[0x5a8]; int state; unsigned int value; };
struct Data { char pad[0xb0]; u16 value; };
extern struct State data_ov002_022ce1a8;
extern struct Data data_ov002_022d0d8c;
struct Count { int count; char pad[0x864]; };
extern struct Count data_ov002_022cf09c[];
extern char data_ov002_022cf08c[];
extern unsigned int func_0202b854(int id);
extern int func_0202e1e0(int x);
extern int func_02030584(int arg);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021ae350(int a, const char *src);
extern int func_ov002_021ba500(int idx);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_021d86ec(int arg0);
extern void func_ov002_021df618(int arg0, int arg1);
/* Original caller supplies only r0-r2; thunk overwrites r3. */
extern void func_ov002_021e1304();
extern void func_ov002_021e2728(int player);
extern int func_ov002_021e277c(int arg0);
/* Original caller supplies no argument; parameter is unused. */
extern void func_ov002_021e2a4c();
/* Original caller supplies no argument; parameter is unused. */
extern void func_ov002_021e2b6c();
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0226b1a8(int arg0, int arg1, int arg2);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
extern void func_ov002_0229ce00(char *dst, const char *fmt, int val);
int func_ov002_02225724(struct Self *self) {
    char buf[0x100];

    switch (data_ov002_022ce1a8.state) {
    case 0x80: { unsigned int player;
        player = self->bit;
        if (data_ov002_022cf09c[player & 1].count == 0) return 0;
        if (func_ov002_021ba500(player) == 0) return 0x64;
        func_ov002_0226b1a8(1 - self->bit, self->id, 0);
        return 0x7f; }
    case 0x7f:
        data_ov002_022ce1a8.value = data_ov002_022d0d8c.value;
        func_ov002_0229ce00(buf, (const char *)0x130, data_ov002_022d0d8c.value);
        func_ov002_021ae350(self->bit, buf);
        return 0x7e;
    case 0x7e:
        func_ov002_021e2a4c();
        return 0x7d;
    case 0x7d: { unsigned int player; char *base; unsigned int id; unsigned int flag; unsigned int offset;
        player = self->bit;
        offset = 0x868 * (player & 1);
        if (data_ov002_022cf09c[player & 1].count != 0) {
            base = data_ov002_022cf08c + offset;

            id = ((struct Card *)(base + 0x260))->id;
            flag = ((struct Card *)(base + 0x260))->bit;
            func_ov002_021df618(player, id);
            if (func_ov002_021c97ac(player, 0xd, 0) == 0) func_ov002_021e2728(player);
            func_ov002_021d86ec(player);
            if (func_0202e1e0(id) != 0 && func_02030584(id) != 0) {
                if (data_ov002_022ce1a8.value == func_0202b854(id)) {
                    func_ov002_021e1304(player, 1, 0);
                } else {
                    if (func_ov002_021bc538(self->bit) != 0 && func_ov002_021ca1d8(self->bit) != 0 && func_ov002_021ca360(self->bit, id) != 0) {
                        func_ov002_0227acc8(flag, base + 0x260, 1, 0);
                    } else {
                        func_ov002_021e1304(player, 1, 0);
                    }
                }
            } else {
                func_ov002_021e1304(player, 1, 0);
                return 0x7d;
            }
        }
        return 0x7c; }
    case 0x7c:
        func_ov002_021e2b6c();
        return 0;
    case 0x64:
        func_ov002_021ae320(self->bit, 0xd);
        return 0x63;
    case 0x63:
        func_ov002_0226af64(1 - self->bit);
        return 0x62;
    case 0x62:
        func_ov002_021e277c(self->bit);
        return 0;
    }
    return 0;
}








