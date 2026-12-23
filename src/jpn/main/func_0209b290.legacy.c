typedef struct { int f_0; int f_4; int f_8; int f_c; } state_021_4clear_t;
typedef struct { unsigned short ready; unsigned short *out; } Result;
extern unsigned short data_021a82ec;
extern int data_021a8304[4];
extern Result data_021a832c[5];
extern state_021_4clear_t data_021a8314;
extern int data_021a82fc;
extern void func_02096134(void *p);
extern int func_02096318(int bit, int idx);
extern void func_02096340(int slot, int value);
extern void func_0209b1a4(int, int, int);
extern void func_0209275c(state_021_4clear_t *p);
void func_0209b290(void) {
    int i;
    if (data_021a82ec != 0) return;
    data_021a82ec = 1;
    data_021a8304[0] = 0;
    data_021a8304[1] = 0;
    func_02096134(data_021a8304);
    while (func_02096318(8, 1) == 0) {}
    func_02096340(8, (int)func_0209b1a4);
    for (i = 0; i < 5; i++) data_021a832c[i].ready = 0;
    func_0209275c(&data_021a8314);
    data_021a82fc = *(int *)0x027ffc3c;
}
