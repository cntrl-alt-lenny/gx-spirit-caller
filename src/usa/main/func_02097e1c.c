/* func_02097e1c: thunk — `func_020980ac` with r3 = mov #0x0. */

typedef struct Node Node;

extern int func_020980ac(Node *self, int buffer, int size, int async);

int func_02097e1c(void *file, void *dst, int length) {
    return func_020980ac(file, (int)dst, length, 0);
}
