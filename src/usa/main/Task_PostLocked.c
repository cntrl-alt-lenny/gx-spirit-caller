/* Task_PostLocked: Task_InvokeLocked sibling — see scouting doc #175.
 * Body: IRQ-bracketed 2-worker dispatch + counter increment +
 * failure cleanup.
 *
 * 21 insns + 1 pool word, 0x74 bytes. Register reuse is critical:
 * r4 holds arg2 initially, then saved-mask; r5 holds arg1 then
 * result. Passing arg2 as `int` (not `unsigned short`) lets mwcc
 * emit the `lsl 16; lsr 16` zero-extension that baserom uses and
 * free r4 for reuse.
 */

typedef struct {
    char _pad_00[0x18];
    int  counter;
    void *handler_ctx;
} manager_t;

extern manager_t data_02104e3c;
extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern void func_0207d284(void *ctx, unsigned short arg);
extern int  func_0207d3ac(void *ctx, void *arg0, int arg1);
extern void func_020067dc(void);

int Task_PostLocked(void *arg0, int arg1, int arg2) {
    int saved = OS_DisableIrq();
    int result;

    func_0207d284(data_02104e3c.handler_ctx, (unsigned short)arg2);
    result = func_0207d3ac(data_02104e3c.handler_ctx, arg0, arg1);
    OS_RestoreIrq(saved);

    data_02104e3c.counter++;
    if (result == 0) {
        func_020067dc();
    }
    return result;
}
