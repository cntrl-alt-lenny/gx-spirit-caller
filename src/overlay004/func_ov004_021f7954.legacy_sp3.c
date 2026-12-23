typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    void *obj;
    u8 pad04[8];
    void *task;
    u16 x;
    u16 y;
    u8 pad14[5];
    u8 height;
    u8 width;
    u8 kind;
} Ov004Cursor;

extern Ov004Cursor *data_ov004_02293c28;
extern u8 data_ov004_02209880[];

extern void *func_ov004_021ff97c(int size, int align);
extern void func_ov004_021ff55c(int x, int y, u16 *pos);
extern void *func_ov004_021fe7a8(int screen, int index, int mode);
extern void func_ov004_021fe224(void *obj, int index, int x, int y);
extern void func_ov004_021fe1b0(void *obj, int index, int priority);
extern void *func_ov004_02200b60(int type, void (*func)(void *task, void *arg), void *arg, int priority);
extern void func_ov004_021f76f4(void *task, void *arg);

void func_ov004_021f7954(int kind, int height, int x, int y, int width) {
    data_ov004_02293c28 = func_ov004_021ff97c(0x20, 4);
    data_ov004_02293c28->kind = kind;
    data_ov004_02293c28->height = height;
    data_ov004_02293c28->width = width;
    func_ov004_021ff55c(x, y, &data_ov004_02293c28->x);
    data_ov004_02293c28->obj = func_ov004_021fe7a8(0, data_ov004_02209880[kind], 1);
    func_ov004_021fe224(data_ov004_02293c28->obj, -1, x, y + width);
    func_ov004_021fe1b0(data_ov004_02293c28->obj, -1, 1);
    data_ov004_02293c28->task = func_ov004_02200b60(0, func_ov004_021f76f4, 0, 0x80);
}
