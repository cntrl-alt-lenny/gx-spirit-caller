extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void func_ov000_021b5414(int state);

void func_ov011_021d2b74(int *out)
{
    int state = Task_PostLocked((void *)0x44, 4, 0);
    func_ov000_021b5414(state);
    *out = state;
}
