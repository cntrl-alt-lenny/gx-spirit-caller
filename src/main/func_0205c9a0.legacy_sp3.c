typedef struct Teardown {
    char pad0[8];
    void *f8;
    int fC;
    char pad10[8];
    void *f18;
    char pad1C[12];
    void *f28;
    char pad2C[12];
    char *f38;
    struct Teardown *next;
} Teardown;
typedef struct { char pad[0x434]; Teardown *head; } State;
typedef struct { State *state; } Context;
typedef struct { char *base; int pad[3]; int kind; int offset; } Item;
struct Self02053e58;
extern void DArray_DeleteItem(struct Self02053e58 *self, int idx);
extern void *DArray_GetItem(char *array, int index);
extern int DArray_GetCount(void *array);
extern int func_02056c34(void *pp, int a, int b, char *src);
extern void func_0205cab4(void *unused, Teardown *p);
extern void func_020604a4(int a, ...);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02100b54[], data_02100b64[], data_02100c68[], data_02100c6c[];
void func_0205c9a0(Context *ctx, Teardown *node) {
    State *state = ctx->state;
    Teardown *prev;
    Teardown *cur;
    Item *item;
    if (node == 0)
        Assert_Fail(data_02100b54, data_02100b64, 0, 0x213);
    prev = state->head;
    if (prev == node) {
        state->head = node->next;
    } else {
        cur = prev->next;
        while (cur != node) {
            if (cur == 0) {
                Assert_Fail(data_02100c68, data_02100b64, 0, 0x225);
                func_020604a4((int)ctx, data_02100c6c);
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        prev->next = node->next;
    }
    while (DArray_GetCount(node->f38) != 0) {
        item = DArray_GetItem(node->f38, 0);
        if (item->kind < 100)
            func_02056c34(ctx, node->fC, item->kind, item->base + item->offset);
        DArray_DeleteItem((struct Self02053e58 *)node->f38, 0);
    }
    func_0205cab4(ctx, node);
}
