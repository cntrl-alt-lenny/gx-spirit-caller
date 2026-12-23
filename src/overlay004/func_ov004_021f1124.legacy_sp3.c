typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unused00[0x14];
    void *background;
} NetworkList;

extern NetworkList *data_ov004_02293bd4;
extern void func_020945f4(void *, u8, unsigned int);
extern void func_ov004_021feec4(void *, int, int, int, int, const u16 *, int);
extern int func_ov004_02200740(const u8 *, int);

void func_ov004_021f1124(const u8 *name, int row) {
    u16 line[17];
    int length;
    int count;
    int i;
    int y;

    func_020945f4(line, 0, sizeof(line));
    length = func_ov004_02200740(name, 0x20);
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        if (name[i] == ' ') {
            line[i] = 0xe01d;
        } else {
            line[i] = name[i];
        }
    }

    y = row * 29 + 2;
    if (length <= 16) {
        y += 5;
    }
    func_ov004_021feec4(data_ov004_02293bd4->background, 0x48, y, 2, 8, line, 1);
    if (length <= 16) {
        return;
    }

    func_020945f4(line, 0, sizeof(line));
    count = length - 16;
    for (i = 0; i < count; i++) {
        if (name[i + 16] == ' ') {
            line[i] = 0xe01d;
        } else {
            line[i] = name[i + 16];
        }
    }
    func_ov004_021feec4(data_ov004_02293bd4->background, 0x48, y + 12, 2, 8, line, 1);
}
