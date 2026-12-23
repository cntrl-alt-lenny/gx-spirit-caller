typedef struct {
    unsigned short x;
    unsigned short y;
} Point;

typedef struct {
    int unk0;
    void *icons[3];
    void *frames[3];
} Menu;

extern Menu *data_ov004_02293bf4;
extern Point data_ov004_0220971c[];
extern unsigned char data_ov004_022096f0[];

extern int func_ov004_021f86a8(int index);
extern void *func_ov004_021fe7a8(int screen, int id, int priority);
extern void func_ov004_021fe224(void *obj, int index, int x, int y);
extern void func_ov004_021fe1b0(void *obj, int index, int priority);

void func_ov004_021f4e7c(void) {
    int type;
    int i;

    for (i = 0; i < 3; i++) {
        type = func_ov004_021f86a8(i);
        if (type == 0xff) {
            type = 3;
        } else {
            data_ov004_02293bf4->frames[i] = func_ov004_021fe7a8(0, 0x11, 1);
            func_ov004_021fe224(data_ov004_02293bf4->frames[i], -1,
                                data_ov004_0220971c[i + 3].x, data_ov004_0220971c[i + 3].y);
            func_ov004_021fe1b0(data_ov004_02293bf4->frames[i], -1, 3);
        }
        data_ov004_02293bf4->icons[i] = func_ov004_021fe7a8(0, data_ov004_022096f0[type], 1);
        func_ov004_021fe224(data_ov004_02293bf4->icons[i], -1,
                            data_ov004_0220971c[i].x, data_ov004_0220971c[i].y);
        func_ov004_021fe1b0(data_ov004_02293bf4->icons[i], -1, 3);
    }
}
