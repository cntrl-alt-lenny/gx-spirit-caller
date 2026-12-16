struct TaskState {
    char pad[0x254];
    void *task254;
    void *task258;
    void *task25c;
    void *task260;
};

extern void Task_InvokeLocked(void *p);
extern char data_ov000_021c758c[];
extern struct TaskState data_ov000_021c75c4;

void func_ov000_021b0e18(void) {
    int active = *(int *)(data_ov000_021c758c + 0x298);
    struct TaskState *s = &data_ov000_021c75c4;

    if (active != 0) {
        Task_InvokeLocked(s->task260);
    }
    if (s->task25c != 0) {
        Task_InvokeLocked(s->task25c);
    }
    if (s->task254 != 0) {
        Task_InvokeLocked(s->task254);
    }
    if (s->task258 != 0) {
        Task_InvokeLocked(s->task258);
    }
}
