typedef unsigned short u16;

typedef struct {
    u16 count;
    int offset;
} Entry;

extern Entry *data_ov004_02293c78[];

extern void Fill32(int value, void *dst, int size);
extern void Copy32(void *src, void *dst, int size);
extern void func_020944a4(void *src, void *dst, int size);

void func_ov004_021fe828(int file, int index, char *dst) {
    Entry *entries = data_ov004_02293c78[file];
    int count = entries[index].count;
    char *src = (char *)entries + entries[index].offset;
    u16 color[4];
    int i;

    Fill32(0, color, sizeof(color));
    for (i = 0; i < count; i++) {
        func_020944a4(src, color, 6);
        Copy32(color, dst, sizeof(color));
        src += 6;
        dst += 8;
    }
}
