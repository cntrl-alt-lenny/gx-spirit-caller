struct State {
    char pad[0xf54];
    void *task;
    int f58;
    int f5c;
    char pad60[0xc];
    int f6c;
    int f70;
    unsigned :19;
    unsigned flag19:1;
    unsigned flag20:1;
    unsigned :11;
    unsigned f78:8;
    unsigned :8;
    unsigned mode:8;
    unsigned :8;
    unsigned :12;
    unsigned f7c:8;
    unsigned first:8;
    unsigned :4;
    unsigned second:8;
    unsigned third:8;
    unsigned fourth:8;
    unsigned :8;
    int f84;
    int current;
};

struct Context {
    char pad[0x1000];
    struct State state;
};

struct Control {
    char pad[0x4c];
    int f4c;
    int f50;
};

struct Status {
    char pad[0xf8c];
    int f8c;
};

struct History {
    char pad[0xb7c];
    int current;
    int previous;
};

extern struct Control data_ov000_021c7b60;
extern struct Status data_ov000_021c8b60;
extern struct Context data_ov000_021c7bac;
extern struct History data_02103fcc;
extern void func_ov000_021b117c(void);
extern void func_ov000_021b0610(unsigned *a, unsigned *b, unsigned *c, unsigned *d);
extern void func_ov000_021adb50(unsigned int v);
extern void func_ov000_021ae368(void);

void func_ov000_021b11b8(void *task) {
    struct Context *ctx = &data_ov000_021c7bac;
    unsigned a, b, c, d;

    data_ov000_021c7b60.f4c = 0;
    data_ov000_021c7b60.f50 = 0;
    data_ov000_021c8b60.f8c = 0;
    if (!task) {
        return;
    }

    func_ov000_021b117c();
    ctx->state.task = task;
    ctx->state.flag19 = 0;
    ctx->state.flag20 = 0;
    ctx->state.f58 = 0;
    ctx->state.f5c = 0;
    ctx->state.f6c = 0;
    ctx->state.f7c = 0;
    ctx->state.f78 = 0;
    ctx->state.mode = 0x10;

    func_ov000_021b0610(&a, &b, &c, &d);
    ctx->state.first = a;
    ctx->state.second = b;
    ctx->state.third = c;
    ctx->state.fourth = d;
    ctx->state.current = data_02103fcc.current;
    func_ov000_021adb50(9);
    func_ov000_021ae368();
}
