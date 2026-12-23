typedef struct Node Node;
struct Node {
    int kind;
    int field4;
    void *handle;
    int fieldc;
    int deadline;
    char pad14[0x28];
    Node *next;
};
typedef struct State {
    char pad0[0x204];
    int handle;
    char pad208[0x22c];
    Node *head;
} State;
typedef struct Context { State *state; } Context;
/* Original caller consumes r0; the existing C definitions incorrectly say void. */
extern int func_02054b28(int *out);
extern int func_02054cf4(int a, unsigned char *b, int *c);
extern int func_02054dfc(int unused0);
extern int func_02054f8c(int a0);
extern int func_020551dc(void *self, int flag);
extern Node *func_0205c6d4(State **a0, int a1, int a2);
extern void func_0205c8b4(void *p);
extern void func_0205c92c(Context *ctx, Node *node);
extern int func_0205caa0(Context *ctx, Node *node);
int func_0205c7bc(Context *ctx) {
    State *state = ctx->state;
    Node *node;
    Node *next;
    int handle;
    if (state->handle != -1 && func_02054f8c(state->handle) != 0) {
        handle = func_02054cf4(state->handle, 0, 0);
        if (handle != -1) {
            node = func_0205c6d4(&ctx->state, -1, 0);
            if (node != 0) {
                node->kind = 0x68;
                node->handle = (void *)handle;
                func_020551dc((void *)handle, 0);
                func_0205c8b4(node->handle);
            } else {
                func_02054dfc(handle);
            }
        }
    }
    node = state->head;
    while (node != 0) {
        int result;
        next = node->next;
        result = func_0205caa0(ctx, node);
        if (node->kind == 0x6a || result != 0 || func_02054b28(0) > node->deadline) {
            func_0205c92c(ctx, node);
        }
        node = next;
    }
    return 0;
}
