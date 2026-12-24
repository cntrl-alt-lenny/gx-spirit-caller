typedef void (*Callback)(int, int, void *);
typedef struct {
    char pad[0x14e4];
    Callback callback;
} State;
extern State *gMbWork;

void func_020a1ac8(int a, int b, void *c) {
    Callback callback = gMbWork->callback;
    if (callback == 0) {
        return;
    }
    callback(a, b, c);
}
