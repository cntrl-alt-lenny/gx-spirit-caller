typedef struct {
    char pad0[0x74];
    unsigned int w74;
    char pad78[0x84 - 0x78];
    unsigned int w84;
    char pad88[0xa4 - 0x88];
    int wa4;
    char pada8[0xd4 - 0xa8];
    short hd4;
    char padd6[0xde - 0xd6];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
} Obj;

extern void func_0209281c(int a, int c);
extern void func_0208f4c4(void);
extern void func_0208f444(int a, int b, int c);
extern void func_0208f3e0(void);
extern void func_0208ff04(int a, int b, int c);
extern void func_0208f280(void);
extern void func_0208f20c(int a, int b, int c);
extern void func_0208f1c0(void);
extern void func_0208fe9c(int a, int b, int c);

int func_020280e8(Obj *o, int a, int b, int c) {
    int r4;
    if (o->b2) {
        r4 = o->w84 & 1;
        if (r4) {
            b += ((int)(o->wa4 << 15) >> 29) << 13;
        }
    } else {
        r4 = o->w74 & 1;
    }
    func_0209281c(a, c);
    switch (o->hd4) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (r4) {
            func_0208f4c4();
            func_0208f444(a, b, c);
            func_0208f3e0();
        } else {
            func_0208ff04(a, b, c);
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (r4) {
            func_0208f280();
            func_0208f20c(a, b, c);
            func_0208f1c0();
        } else {
            func_0208fe9c(a, b, c);
        }
        break;
    }
    return 1;
}
