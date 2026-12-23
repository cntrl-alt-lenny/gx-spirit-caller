typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 value;
    u16 pad;
} Entry;

typedef struct {
    int pad[4];
    void *objects[1];
} Work;

extern u8 data_ov004_02293bf0;
extern Work *data_ov004_02293bf4;
extern Entry data_ov004_0220971c[];
extern Entry data_ov004_0220971e[];

extern char *func_ov004_021fe478(void *obj, int index);
extern void func_ov004_021fe828(int file, int index, char *dst);
extern void func_ov004_021fe224(void *obj, int index, int x, int y);
extern void func_ov004_021fe1b0(void *obj, int index, int priority);

void func_ov004_021f4540(void) {
    int i = data_ov004_02293bf0 - 4;

    func_ov004_021fe828(0, 0x32, func_ov004_021fe478(data_ov004_02293bf4->objects[i], 0));
    func_ov004_021fe224(data_ov004_02293bf4->objects[i], -1,
                        data_ov004_0220971c[i + 3].value, data_ov004_0220971e[i + 3].value);
    func_ov004_021fe1b0(data_ov004_02293bf4->objects[i], -1, 3);
}
