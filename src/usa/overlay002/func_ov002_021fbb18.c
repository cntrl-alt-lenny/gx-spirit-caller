typedef struct {
    unsigned short f0;
    unsigned short bit0:1;
    unsigned short rest:15;
    char pad4[4];
    unsigned short masks[2];
    unsigned short total;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
typedef struct { char pad[0xd70]; int slot, first, second; } Request;
extern State data_ov002_022ce1a8;
extern Request data_ov002_022d008c;
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021c8400(int player, int slot);
extern void func_ov002_021dec40(unsigned short *p, int arg1);
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
int func_ov002_021fbb18(Self *p) {
    int slot, bit;
    switch(data_ov002_022ce1a8.state) {
    case 0:
        p->masks[1] = 0;
        p->masks[0] = 0;
        p->total = 0;
        func_ov002_021ae320(p->bit0, 0x3a);
        data_ov002_022ce1a8.state++;
    case 1:
        func_ov002_02259274(p->bit0, p->f0, (int)func_ov002_021e7494);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if(func_ov002_0225930c()) {
            slot = data_ov002_022d008c.slot;
            bit = data_ov002_022d008c.first + data_ov002_022d008c.second;
            p->total += func_ov002_021c8400(slot, bit);
            p->masks[slot] |= 1 << bit;
            if(func_ov002_02257790(p, func_ov002_021e7494) == 0) {
                data_ov002_022ce1a8.state++;
                return 0;
            } else {
                data_ov002_022ce1a8.state--;
                return 0;
            }
        } else {
            if(p->total == 0) { data_ov002_022ce1a8.state = 0; return 0; }
            data_ov002_022ce1a8.state++;
            return 0;
        }
    case 3:
        func_ov002_021dec40((unsigned short *)p, p->masks[0] | (p->masks[1] << 16));
        data_ov002_022ce1a8.state++;
        return 0;
    }
    return 1;
}

