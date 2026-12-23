typedef struct {
    unsigned short unk_0;
    unsigned short unk_2;
    unsigned short unk_4;
    unsigned short unk_6;
} Ov004Rect;

extern void func_ov004_021f7350(int index, Ov004Rect *rect);
extern int func_ov004_021ffcbc(Ov004Rect *rect);

int func_ov004_021f7430(void) {
    Ov004Rect rect;
    int i;

    for (i = 2; i <= 3; i++) {
        func_ov004_021f7350(i, &rect);
        if (func_ov004_021ffcbc(&rect)) {
            return i;
        }
    }
    return 0;
}
