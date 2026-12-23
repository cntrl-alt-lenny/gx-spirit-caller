typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Rect;

typedef struct {
    u8 index[14];
} IndexTable;

extern const IndexTable data_ov004_0220962c;
extern const Rect data_ov004_022096c0[];
extern const Rect data_ov004_022096c2[];
extern const Rect data_ov004_022096c4[];
extern u8 data_ov004_02293bc4;
extern u8 data_ov004_02293bcc;
extern void func_ov004_021e3ce4(int, int, int, int);

void func_ov004_021f085c(void) {
    IndexTable table = data_ov004_0220962c;
    Rect rect;
    int index = table.index[data_ov004_02293bc4];

    if (index >= 3) {
        func_ov004_021e3ce4(3, data_ov004_022096c0[index].x, data_ov004_022096c4[index].x,
                            data_ov004_022096c2[index].x);
        return;
    }
    rect = data_ov004_022096c0[index];
    rect.y += 0x1d * data_ov004_02293bcc;
    func_ov004_021e3ce4(1, rect.x, rect.width, rect.y);
}
