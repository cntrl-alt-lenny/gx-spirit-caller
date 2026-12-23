typedef struct Config {
    int mode;
    int pad[5];
    int (*alloc)(int);
    int f1c;
    int f20;
    int size;
    int buffer;
    void *value;
    int width;
    int height;
} Config;
typedef struct State {
    int mode;
    int (*alloc)(int);
    int f8;
    void (*callback)(void);
    int (*ready)(void);
    int f14;
    int f18;
    int buffer;
    int size;
    int width;
    int f28;
    int f2c;
} State;
extern Config *data_0219ebf8;
extern State data_0219ec0c;
extern int data_0219ebfc, data_0219ec00, data_0219ec04, data_0219ee3c;
extern short data_02101d84[];
extern int func_0206ba3c(void);
extern void func_0206ba60(void);
extern void func_0206ba78(void);
extern void func_0206db48(void);
extern void func_02073974(int a, int b, int c, int d);
extern void func_02073fa0(void *value);
extern void func_0207403c(void *p);
extern void func_020740ac(State *p);
extern void func_0207cad4(int arg);
extern void func_02094500(void *dest, int value, unsigned int size);
void func_0206baf4(void) {
    State *s = &data_0219ec0c;
    Config *cfg = data_0219ebf8;
    int width, height;
    void *value;
    func_02094500(s, 0, 0x30);
    s->alloc = cfg->alloc;
    s->f8 = cfg->f1c;
    s->ready = func_0206ba3c;
    s->f14 = 0;
    s->f18 = 0;
    s->f2c = data_0219ebfc;
    if (cfg->size) s->size = cfg->size;
    else s->size = 0x4000;
    if (cfg->buffer) s->buffer = cfg->buffer;
    else s->buffer = data_0219ebf8->alloc(s->size);
    width = cfg->width;
    height = cfg->height;
    if (!width) width = 0x240;
    if (!height) height = 0x10c0;
    s->width = width - 0x28;
    data_02101d84[1] = height;
    data_02101d84[2] = height / 2;
    data_0219ee3c = 0;
    if (cfg->mode) {
        data_0219ec04 = 1;
        s->mode = 0;
        s->callback = func_0206ba60;
        s->f28 = data_0219ec00;
    } else {
        data_0219ec04 = 0;
        s->mode = 1;
        s->callback = func_0206ba78;
    }
    value = cfg->value;
    if (!value) value = (void *)0xb;
    func_02073fa0(value);
    func_0207cad4((int)func_02073974);
    func_0207403c(func_0206db48);
    func_020740ac(s);
}

