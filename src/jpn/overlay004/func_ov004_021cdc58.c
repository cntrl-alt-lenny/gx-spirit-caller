typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8 : 8; unsigned int : 24; };
    unsigned char _pad20[4];
    struct { unsigned int : 17; unsigned int mid4 : 4; unsigned int : 11; };
} state_t;
extern state_t data_02102bb0;
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void Task_InvokeLocked(void *p);
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02004f3c(int a, char *b, int c, int d, int e, int f);
extern int func_02005488(char *text, int size);
extern void func_02094410(int value, void *dest, int size);
extern void func_0209281c(void *p, int size);
extern void func_0208fca8(void *src, int offset, int size);
void func_ov004_021cdc58(int tile, char *text) {
    int buffer;
    int x;
    int i;
    int offset;
    buffer = Task_PostLocked((void *)0x400, 4, 0);
    func_02094410(0, (void *)buffer, 0x400);
    func_02001cec(&data_02102bb0, 0x10, 2);
    x = 0x40 - func_02005488(text, 0xc) / 2;
    if (x < 0) x = 0;
    func_02004f3c((int)&data_02102bb0, text, buffer, x, 1, 0xc);
    func_0209281c((void *)buffer, 0x400);
    offset = (tile << 11) / 2 + 0x400;
    for (i = 0; i < 4; i++) {
        func_0208fca8((void *)(buffer + i * 0x80), offset, 0x80);
        func_0208fca8((void *)(buffer + i * 0x80 + 0x200), (tile << 11) / 2 + 0x400 + (i * 2 + 1) * 0x80, 0x80);
        offset += 0x100;
    }
    Task_InvokeLocked((void *)buffer);
}

