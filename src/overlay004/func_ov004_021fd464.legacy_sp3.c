typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad_0[0x64a];
    u16 unk_64a;
    u8 pad_64c[0xa90 - 0x64c];
    u8 unk_a90;
    u8 pad_a91[0xa98 - 0xa91];
    int unk_a98;
} Work;

extern Work *data_ov004_02293c6c;

extern void func_02093bfc(void);
extern void func_ov004_021fbaa4(void);
extern u16 func_ov004_021fbfa4(void);
extern int func_ov004_021fc1d4(void);
extern int func_ov004_021fc2ac(void);

void func_ov004_021fd464(void) {
    switch (func_ov004_021fc2ac()) {
    case 1:
        func_ov004_021fc1d4();
        break;
    case 7:
        data_ov004_02293c6c->unk_64a = func_ov004_021fbfa4();
        data_ov004_02293c6c->unk_a98 = 0;
        data_ov004_02293c6c->unk_a90 = 3;
        break;
    case 0:
        data_ov004_02293c6c->unk_a98 = 0;
        data_ov004_02293c6c->unk_a90 = 3;
        break;
    case 9:
        func_ov004_021fbaa4();
        break;
    case 3:
        break;
    default:
        func_02093bfc();
        break;
    }
}
