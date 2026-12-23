typedef struct {
    char unk_00[0x8];
    void *unk_08;
} Ov004State_02293ac8;

extern Ov004State_02293ac8 *data_ov004_02293ac8;
extern void func_ov004_021fe178(void *obj, int index, int *x, int *y);
extern void func_ov004_021e3574(int y);
extern void func_ov004_021e3234(void);
extern void func_ov004_02200acc(void *obj, void (*callback)(void));

void func_ov004_021e32b0(void *obj) {
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293ac8->unk_08, 0, &x, &y);
    y += 4;
    func_ov004_021e3574(y);
    if (y >= 0xc0) {
        func_ov004_02200acc(obj, func_ov004_021e3234);
    }
}
