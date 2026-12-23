typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 x;
    u16 y;
} Pos;

typedef struct {
    void *objs[5];
    u8 pad14[3];
    u8 sel;
} Screen;

extern Screen *data_ov004_02293ac8;
extern u8 data_ov004_02208f70[];
extern Pos data_ov004_02208f78[];
extern Pos data_ov004_02208f68;
extern u8 data_ov004_02208f90[][2];
extern void func_ov004_021fe224(void *obj, int index, int x, int y);

void func_ov004_021e3574(int base)
{
    u8 count = data_ov004_02208f70[data_ov004_02293ac8->sel];
    int y = base + data_ov004_02208f78[0].y - data_ov004_02208f68.y;
    int i;

    func_ov004_021fe224(data_ov004_02293ac8->objs[2], -1, data_ov004_02208f68.x, base);
    for (i = 0; i < count; i++) {
        func_ov004_021fe224(data_ov004_02293ac8->objs[i], -1,
                            data_ov004_02208f78[data_ov004_02208f90[data_ov004_02293ac8->sel][i]].x, y);
    }
}
