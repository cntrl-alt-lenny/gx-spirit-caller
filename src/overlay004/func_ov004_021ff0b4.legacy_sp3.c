typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unk_00[0x30];
    void *buf;
    u8 unk_34[4];
} Obj;

typedef struct {
    u8 unk_000[0x718];
    Obj objs[2];
    u8 unk_788[0xc];
    u8 flags[2];
} Work;

typedef struct {
    u16 width;
    u16 height;
} Size;

extern Work *data_ov004_02293c84;
extern u16 data_ov004_02209a44[];
extern Size data_ov004_02209a48[];

extern void func_02092904(void *p, int n);
extern void func_0208f988(void *a, int b, u32 c);
extern void func_0208f920(void *a, int b, u32 c);

void func_ov004_021ff0b4(int unused, u8 *flag)
{
    int size;

    if (*flag == 0) {
        return;
    }
    if (flag == &data_ov004_02293c84->flags[0]) {
        size = (data_ov004_02209a48[0].width * data_ov004_02209a48[0].height) << 5;
        func_02092904(data_ov004_02293c84->objs[0].buf, size);
        func_0208f988(data_ov004_02293c84->objs[0].buf, data_ov004_02209a44[0] << 5, size);
    } else {
        size = (data_ov004_02209a48[1].width * data_ov004_02209a48[1].height) << 5;
        func_02092904(data_ov004_02293c84->objs[1].buf, size);
        func_0208f920(data_ov004_02293c84->objs[1].buf, data_ov004_02209a44[1] << 5, size);
    }
    *flag = 0;
}
