typedef unsigned short u16;
typedef unsigned int u32;
struct Entry { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 index; u16 count; };
struct State { char pad[0x5a8]; int state; };
struct Data { char pad[0xd44]; int count; };
extern struct State data_ov002_022ce1a8;
extern struct Data data_ov002_022d008c;
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021af8f0(int, int, int, int);
extern u32 *func_ov002_021aff6c(int id);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
/* Original supplies fewer arguments than these definitions' unused slots. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02230fa4(struct Entry *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021ca1d8(self->player) == 0) return 0;
        if (func_ov002_021bc538(self->player) < 2) return 0;
        if (func_ov002_022535a4(self->player, self->id, 0) < 2) {
            func_ov002_021ae320(self->player, 0x15);
            return 0x6e;
        } else {
            func_ov002_021ae320(self->player, 0x11d);
            return 0x7f;
        }
    case 0x7f:
        func_ov002_021af8f0(self->player, 8, self->id, 0);
        return 0x7d;
    case 0x7d:
        self->index = 0;
        self->count = data_ov002_022d008c.count;
        func_ov002_021e2a4c();
        return 0x7c;
    case 0x7c:
        if (self->index < self->count) {
            u32 *p = func_ov002_021aff6c(self->index + 1);
            func_ov002_0227acc8(self->player, p, 1, self->id << 16);
            self->index++;
            return 0x7c;
        }
        func_ov002_021e2b6c();
        return 0x64;
    case 0x6e:
        func_ov002_0226af64(1 - self->player);
        return 0x64;
    case 0x64:
        func_ov002_021e277c(self->player);
        return 0;
    }
    return 0;
}
