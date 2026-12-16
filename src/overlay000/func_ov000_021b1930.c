typedef unsigned long long u64;

struct Rng { u64 state, mult, add; };
struct OverlayState {
    unsigned char pad[0xfc0];
    unsigned timer:10;
    unsigned mode:8;
};
struct OverlayWork {
    unsigned char pad[0x1f74];
    unsigned timer:10;
};

extern struct Rng data_02102c64;
extern struct OverlayState data_ov000_021c8c40;
extern struct OverlayWork data_ov000_021c7c8c;
extern int func_02037208(int a0, int r1, int r2, int r3);

static inline unsigned nextRandom(unsigned limit) {
    data_02102c64.state = data_02102c64.mult * data_02102c64.state + data_02102c64.add;
    return ((u64)(unsigned)(data_02102c64.state >> 32) * limit) >> 32;
}

void func_ov000_021b1930(void) {
    struct OverlayWork *work = &data_ov000_021c7c8c;
    int timer = data_ov000_021c8c40.timer;
    int variant;

    switch (data_ov000_021c8c40.mode) {
    case 1:
        if (timer == 0) {
            variant = nextRandom(2);
            timer = (60 << variant) + nextRandom(196);
            func_02037208(193 + variant, -1, 0, 1);
        } else {
            timer--;
        }
        break;
    case 2:
        if (timer == 0) {
            variant = nextRandom(2);
            timer = 128 + nextRandom(129);
            func_02037208(196 + variant, -1, 0, 1);
        } else {
            timer--;
        }
        break;
    }
    work->timer = timer;
}
