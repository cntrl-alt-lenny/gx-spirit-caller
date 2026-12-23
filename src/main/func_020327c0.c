/* func_020327c0: release the memory at 0xea8 with the caller's own function (func_02032e6c). */
typedef struct {
    char pad0[0xea8];
    void *unkea8;
} Context;

extern int func_02032e6c(void *context, void *p);

void func_020327c0(Context *context) {
    if (context->unkea8 == 0) return;
    func_02032e6c(context, context->unkea8);
    context->unkea8 = 0;
}
