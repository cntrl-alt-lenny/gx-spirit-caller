typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 name[0x20];
    u8 unused20[8];
    u8 status;
    u8 flags;
} Network;

typedef struct {
    Network *networks;
    void *palette;
    void *map;
    void *background;
    u8 unused10[0x41];
    u8 visibleCount;
} NetworkList;

extern NetworkList *data_ov004_02293bb4;
extern void func_020945f4(void *, u8, unsigned int);
extern void func_ov004_021feec4(void *, int, int, int, int, const u16 *, int);
extern int func_ov004_02200740(const u8 *, int);

void func_ov004_021ecf78(int index, int row) {
    u16 line[17];
    int length;
    int count;
    int i;
    int y;

    length = func_ov004_02200740(data_ov004_02293bb4->networks[index].name, 0x20);
    y = row * 28;
    if (index >= data_ov004_02293bb4->visibleCount) {
        return;
    }
    if (length <= 16) {
        y += 6;
    }

    func_020945f4(line, 0, sizeof(line));
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        line[i] = data_ov004_02293bb4->networks[index].name[i];
    }
    func_ov004_021feec4(data_ov004_02293bb4->background, 10, y, 2, 10, line, 1);
    if (length <= 16) {
        return;
    }

    func_020945f4(line, 0, sizeof(line));
    count = length - 16;
    for (i = 0; i < count; i++) {
        line[i] = data_ov004_02293bb4->networks[index].name[i + 16];
    }
    func_ov004_021feec4(data_ov004_02293bb4->background, 10, y + 12, 2, 10, line, 1);
}
