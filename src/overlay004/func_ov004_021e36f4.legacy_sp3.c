typedef unsigned char u8;
typedef signed char s8;

typedef struct {
    void *buttons[2];
    void *bg;
    void *task;
    u8 unk10[6];
    s8 selected;
    u8 kind;
    u8 unk18[4];
} Dialog;

extern u8 data_ov004_02208f70[];
extern u8 data_ov004_02208f80[][2];
extern Dialog *data_ov004_02293ac8;

extern void func_ov004_021e3500(void *task, void *arg);
extern void func_ov004_021e3574(int y);
extern void *func_ov004_021fe7a8(int screen, int id, int flag);
extern void func_ov004_021fe1b0(void *obj, int index, int priority);
extern void *func_ov004_021ff97c(unsigned int size, int align);
extern void *func_ov004_02200b60(int type, void (*func)(void *, void *), void *arg, int priority);

void func_ov004_021e36f4(int kind)
{
    int count = data_ov004_02208f70[kind];
    int i;

    data_ov004_02293ac8 = func_ov004_021ff97c(sizeof(Dialog), 4);
    data_ov004_02293ac8->selected = -2;
    data_ov004_02293ac8->kind = kind;
    for (i = 0; i < count; i++) {
        data_ov004_02293ac8->buttons[i] = func_ov004_021fe7a8(0, data_ov004_02208f80[kind][i], 1);
        func_ov004_021fe1b0(data_ov004_02293ac8->buttons[i], -1, 1);
    }
    data_ov004_02293ac8->bg = func_ov004_021fe7a8(0, 1, 1);
    func_ov004_021fe1b0(data_ov004_02293ac8->bg, -1, 1);
    func_ov004_021e3574(0xc0);
    data_ov004_02293ac8->task = func_ov004_02200b60(0, func_ov004_021e3500, 0, 0x78);
}
