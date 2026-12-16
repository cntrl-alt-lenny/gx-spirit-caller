extern void Task_InvokeLocked(void *p);
extern void *data_ov000_021c9d58[2];

void func_ov000_021b31f4(void) {
    if (data_ov000_021c9d58[0] == 0) return;

    Task_InvokeLocked(data_ov000_021c9d58[0]);
    Task_InvokeLocked(data_ov000_021c9d58[1]);
    data_ov000_021c9d58[0] = 0;
    data_ov000_021c9d58[1] = 0;
}
