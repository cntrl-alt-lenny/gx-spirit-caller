/* func_0209ed1c: thunk — `func_0209ed2c` with r1 = mov #0x1. */

typedef struct ParentCallback ParentCallback;

extern int func_0209ed2c(void *callback, int flag);

int func_0209ed1c(void (*callback)(ParentCallback *)) {
    return func_0209ed2c(callback, 0x1);
}
