/* func_0209ee10: thunk — `func_0209ee20` with r1 = mov #0x1. */

typedef struct ParentCallback ParentCallback;

extern int func_0209ee20(void *callback, int flag);

int func_0209ee10(void (*callback)(ParentCallback *)) {
    return func_0209ee20(callback, 0x1);
}
