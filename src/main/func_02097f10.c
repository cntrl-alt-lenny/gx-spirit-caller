/* func_02097f10: thunk — `func_020981a0` with r3 = mov #0x0. */

typedef struct Node Node;

extern int func_020981a0(Node *self, int buffer, int size, int async);

int func_02097f10(void *file, void *dst, int length) {
    return func_020981a0(file, (int)dst, length, 0);
}
