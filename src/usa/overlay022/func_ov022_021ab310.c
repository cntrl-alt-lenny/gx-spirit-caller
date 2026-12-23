typedef struct {
    char pad[0x874];
    void *task874;
    void *task878;
} OverlayState;
/* 021ab9c0 is the start of the block of memory that OverlayState lies in, 0x48
 * bytes further on: task874 here is the same word as state->task874. */
typedef struct {
    char pad[0x8bc];
    void *task874;
} OverlayControl;
extern OverlayState data_ov022_021aba08;
extern OverlayControl data_ov022_021ab9c0;
extern int func_02036540(unsigned int id, int arg);
extern void Task_Invoke(void *p);
extern void func_02005898(void);

int func_ov022_021ab310(void) {
    OverlayState *state = &data_ov022_021aba08;
    func_02036540(0x8f00000, 0);
    func_02036540(0x8f00003, 0);
    if (data_ov022_021ab9c0.task874 != 0) {
        Task_Invoke(state->task874);
        state->task874 = 0;
    }
    if (state->task878 != 0) {
        Task_Invoke(state->task878);
        state->task878 = 0;
    }
    func_02005898();
    return 1;
}
