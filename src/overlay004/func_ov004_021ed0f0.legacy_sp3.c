typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unk_00[0xc];
    void *unk_0c;
    u8 unk_10[0x41];
    u8 unk_51;
} Ov004Work;

extern u16 data_ov004_02293bb0;
extern Ov004Work *data_ov004_02293bb4;

extern int func_0208bde0(int numer, int denom);
extern void func_ov004_021ece2c(void);
extern void func_ov004_021eceec(int index, int slot);
extern void func_ov004_021ecf78(int index, int slot);
extern void func_ov004_021fedac(void *obj);
extern void func_ov004_021fee74(void *obj, int arg);

void func_ov004_021ed0f0(void) {
    int first = func_0208bde0(data_ov004_02293bb0, 0x1c);
    int count = data_ov004_02293bb4->unk_51;
    int index;
    int i;

    func_ov004_021fee74(data_ov004_02293bb4->unk_0c, 0);
    if (count > 5) {
        count = 5;
    }
    for (index = first, i = 0; i < count; i++, index++) {
        func_ov004_021ecf78(index, i);
    }
    for (i = 0; i < count; i++) {
        func_ov004_021eceec(first, i);
        first++;
    }
    func_ov004_021fedac(data_ov004_02293bb4->unk_0c);
    func_ov004_021ece2c();
}
