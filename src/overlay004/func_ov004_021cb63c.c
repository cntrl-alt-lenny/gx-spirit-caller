typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int :24; };
    unsigned char _pad20[4];
    struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; };
} state_t;
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void Task_InvokeLocked(void *p);
extern void func_02001d0c(state_t *p, int a, int b);
extern void func_02004f58(int a, int b, int c, int d, int e, int f);
extern int func_020054a4(int text, int size);
extern void func_02094504(int value, int dest, int size);
extern void func_02092904(int addr, int size);
extern void func_0208fd30(int src, int offset, int size);
extern state_t data_02102c90;
extern struct {
    char pad0[0x3ca4];
    int slots[1];
} data_ov004_0220b500;

void func_ov004_021cb63c(int index, int text, int width) {
    int size = (width << 4) / 2;
    int buffer = Task_PostLocked((void *)size, 4, 0);
    int x;
    int i;
    func_02094504(0, buffer, size);
    func_02001d0c(&data_02102c90, width / 8, 2);
    int *entry = &data_ov004_0220b500.slots[index];
    *entry = func_020054a4(text, 12);
    x = width / 2 - *entry / 2;
    if (x < 0) x = 0;
    func_02004f58((int)&data_02102c90, text, buffer, x, 1, 12);
    func_02092904(buffer, size);
    for (i = 0; i < width / 32; i++) {
        func_0208fd30(buffer + i * 128, (index * width << 4) / 2 + 0xc80 + i * 256, 128);
        func_0208fd30(buffer + i * 128 + size / 2, (index * width << 4) / 2 + 0xc80 + (i * 2 + 1) * 128, 128);
    }
    Task_InvokeLocked((void *)buffer);
}
