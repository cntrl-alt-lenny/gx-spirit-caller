typedef unsigned int u32;
typedef unsigned short u16;
struct Obj { u16 id; u16 side : 1; u16 rest : 15; };
struct State { char pad[0x5a8]; int state; int count; int index; };
extern struct State data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern u32 *func_ov002_021aff6c(int id);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
/* Original caller supplies no argument to these unused-argument functions. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02238978(struct Obj *p) {
    int n;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021ca1d8(p->side) == 0) return 0;
        n = func_ov002_022535a4(p->side, p->id, 0);
        if (n == 0) return 0;
        if (n >= func_ov002_021bc538(p->side))
            n = func_ov002_021bc538(p->side);
        func_ov002_021ae320(p->side, 0x11d);
        data_ov002_022ce1a8.count = n;
        data_ov002_022ce1a8.index = 0;
        return 0x7f;
    case 0x7f:
        n = data_ov002_022ce1a8.count;
        if (n >= 0x20) n = 0x20;
        func_ov002_021af8f0(p->side, n + 6, p->id, 0);
        func_ov002_021e2a4c();
        return 0x7e;
    case 0x7e:
        if (data_ov002_022ce1a8.index < data_ov002_022ce1a8.count) {
            u32 *entry = func_ov002_021aff6c(data_ov002_022ce1a8.index + 1);
            func_ov002_0227acc8(p->side, entry, 1, p->id << 16);
            data_ov002_022ce1a8.index++;
            return 0x7e;
        }
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}

