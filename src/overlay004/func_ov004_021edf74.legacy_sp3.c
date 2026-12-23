typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *networks;
    u8 unused04[0x8];
    void *window;
    u8 unused10[0x2c];
    void *task;
    u8 unused40[0x11];
    u8 count;
    u8 unused52[0xa];
} NetworkList;

extern NetworkList *data_ov004_02293bb4;
extern u16 data_ov004_02293bb0;
extern u8 data_ov004_02293bac;

extern void *func_ov004_021ff97c(u32 size, int align);
extern void func_ov004_021e78e0(int *a, int *b);
extern int func_ov004_021f7cd8(void **networks);
extern void func_ov004_021ede14(void);
extern void func_ov004_021e3e48(void);
extern int func_ov004_021e3834(int id, int pos, int value);
extern void func_ov004_021e3ac0(int);
extern void func_ov004_021edd68(void);
extern void func_ov004_021edbe4(void);
extern void *func_ov004_021ff18c(int screen, int index);
extern void func_ov004_021ecc38(void *task, void *arg);
extern void *func_ov004_02200b60(int type, void (*func)(void *, void *), void *arg, int priority);
extern void func_ov004_021ed0f0(void);
extern void func_ov004_021ecbe4(void);
extern void func_ov004_021edb88(void);
extern void func_ov004_021e7958(void (*func)(void));

void func_ov004_021edf74(void) {
    int state;

    data_ov004_02293bb4 = func_ov004_021ff97c(0x5c, 4);
    func_ov004_021e78e0(&state, 0);
    if (state == 0) {
        data_ov004_02293bac = 0;
        data_ov004_02293bb0 = 0;
    }
    data_ov004_02293bb4->count = func_ov004_021f7cd8(&data_ov004_02293bb4->networks);
    func_ov004_021ede14();
    func_ov004_021e3e48();
    func_ov004_021e3834(0x34, -1, 0);
    func_ov004_021e3ac0(2);
    func_ov004_021edd68();
    func_ov004_021edbe4();
    data_ov004_02293bb4->window = func_ov004_021ff18c(0, 0);
    data_ov004_02293bb4->task = func_ov004_02200b60(1, func_ov004_021ecc38, 0, 0x6e);
    func_ov004_021ed0f0();
    func_ov004_021ecbe4();
    func_ov004_021e7958(func_ov004_021edb88);
}
