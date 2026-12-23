extern void Task_InvokeLocked(void *p);
extern void *data_ov000_021c9c78[2];

void func_ov000_021b3108(void) {
    if (data_ov000_021c9c78[0] == 0) return;

    Task_InvokeLocked(data_ov000_021c9c78[0]);
    Task_InvokeLocked(data_ov000_021c9c78[1]);
    data_ov000_021c9c78[0] = 0;
    data_ov000_021c9c78[1] = 0;
}
