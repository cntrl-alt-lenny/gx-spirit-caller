typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct Ov002Self;
struct node;
struct Node;
struct State { char pad[0x5a8]; int state; int count; };
struct Command { char pad[0xd70]; int a; int b; int c; };
extern struct State data_ov002_022ce1a8;
extern struct Command data_ov002_022d008c;
extern int func_ov002_021e95b0(struct Ov002Self *, int, int);
extern int func_ov002_021ebd98(void *, int, int);
extern int func_ov002_0223de48(struct Node *, int, int *);
extern u16 func_ov002_0223dda4(struct node *, int);
extern int func_ov002_02257564(int, int, int);
extern int func_ov002_021deaf0(int, int, int);
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_021e2a4c(int);
/* Original caller supplies no arguments; definition parameter is unused. */
extern void func_ov002_021e2b6c();
extern void func_ov002_021ae320(int, int);
extern void func_ov002_02259274(int, int, int);
extern int func_ov002_0225930c(void);
extern int func_ov002_021de3c0(int, int, int);
int func_ov002_0222e314(struct Self *self) {
    int callback;
    int limit;
    int event;
    switch (self->id) {
    case 0x179f:
        callback = (int)func_ov002_021e95b0;
        event = 0x62;
        limit = 1;
        break;
    case 0x17b8:
        callback = (int)func_ov002_021ebd98;
        event = 0x8e;
        limit = 2;
        break;
    }
    switch (data_ov002_022ce1a8.state) {
    case 0x80: {
        unsigned int packed;
        int low, high;
        if (func_ov002_0223de48((struct Node *)self, 0, 0) == 0) break;
        packed = func_ov002_0223dda4((struct node *)self, 0);
        low = packed & 0xff;
        high = ((u16)packed >> 8) & 0xff;
        if (func_ov002_02257564((int)self, low, high) == 0) break;
        if (func_ov002_021deaf0((int)self, low, high) == 0) break;
        return func_ov002_02257790(self, callback) ? 0x7f : 0;
    }
    case 0x7f: {
        int r = func_ov002_02257790(self, callback);
        if (r == 0) return 0;
        func_ov002_021e2a4c(r);
        data_ov002_022ce1a8.count = 0;
        return 0x7e;
    }
    case 0x7e:
        if (data_ov002_022ce1a8.count == 0) func_ov002_021ae320(self->side, event);
        func_ov002_02259274(self->side, self->id, callback);
        return 0x7d;
    case 0x7d:
        if (func_ov002_0225930c()) {
            func_ov002_021de3c0((int)self, data_ov002_022d008c.a, data_ov002_022d008c.b + data_ov002_022d008c.c);
            if (++data_ov002_022ce1a8.count < limit) return 0x7e;
            return 0x7c;
        }
        return data_ov002_022ce1a8.count ? 0x7c : 0x7e;
    case 0x7c:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}



