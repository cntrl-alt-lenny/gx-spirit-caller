typedef struct {
    int pad[4];
    int state;
} Shared;

typedef struct {
    int pad;
    Shared *shared;
} Context;

extern void *func_0209dbb4(void);
extern int func_0209da94(int count, ...);
extern void func_020927e4(void *ptr, int size);
extern void func_02092800(void *ptr, int size);
extern void func_0209dd68(int idx, int b);
/* The original supplies four arguments; the fifth definition parameter is unused. */
extern int func_0209dc3c();

int func_0209f708(int arg0, void *buffer, unsigned int size) {
    Context *ctx = func_0209dbb4();
    int result = func_0209da94(1, 8);
    if (result != 0) {
        return result;
    }
    func_020927e4(&ctx->shared->state, 4);
    if (ctx->shared->state == 1) {
        return 3;
    }
    if (size < 0x10) {
        return 6;
    }
    if (buffer == 0) {
        return 6;
    }
    func_02092800(buffer, size);
    func_0209dd68(0x11, arg0);
    result = func_0209dc3c(0x11, 2, buffer, size);
    if (result == 0) {
        result = 2;
    }
    return result;
}
