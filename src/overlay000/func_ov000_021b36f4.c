extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void Fill32(unsigned int value, int dest, unsigned int size);
extern void func_ov000_021b3920(int obj, int count);

void func_ov000_021b36f4(int *out, int count) {
    int obj = *out;

    if (!obj) {
        obj = Task_PostLocked(0x14, 4, 0);
        Fill32(0, obj, 0x14);
    }
    func_ov000_021b3920(obj, count);
    *out = obj;
}
