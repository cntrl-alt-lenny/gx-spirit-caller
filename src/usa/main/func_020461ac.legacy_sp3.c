typedef void (*Handler)(int, int, int);
typedef void (*WideHandler)(int, int, int, int, int, int);
typedef struct {
    char pad0[0x24];
    int state;
    int old_state;
    unsigned char selection;
    char pad2d[0x37];
    int current;
    char pad68[0x18];
    Handler handler;
    int handler_arg;
    WideHandler wide_handler;
    int wide_arg;
    char pad90[0x2d1];
    unsigned char count;
    char pad362[7];
    volatile unsigned char mode;
    char pad36a[0xde];
    int entries[41];
    int flag;
    char pad4f0[0x12c];
    unsigned char values[32];
    int mask;
} Context;
extern Context *data_0219da0c;
extern int func_020465b0(unsigned char *arr, int count);
extern void func_0204664c(int arg);
extern void func_0204f958(void);
extern void func_0204ff98(void);
void func_020461ac(int a, int b, int c, int d, int e) {
    int i;
    if (a == 0 && b != 0) {
        if (data_0219da0c->flag == 0) {
            func_0204ff98();
            func_0204664c(3);
        }
    } else if (a == 0) {
        func_0204664c(6);
        for (i = 0; i <= data_0219da0c->count; i++) {
            if (data_0219da0c->current == data_0219da0c->entries[i]) {
                data_0219da0c->selection = data_0219da0c->values[i];
                break;
            }
        }
    }
    data_0219da0c->mask = func_020465b0(data_0219da0c->values, data_0219da0c->count + 1);
    func_0204f958();
    if (data_0219da0c->mode == 2 || data_0219da0c->mode == 3) {
        data_0219da0c->wide_handler(a, b, c, d, e, data_0219da0c->wide_arg);
    } else {
        data_0219da0c->handler(a, b, data_0219da0c->handler_arg);
    }
    if (a != 0 && data_0219da0c != 0 && data_0219da0c->state == 5) {
        func_0204664c(3);
    }
}

