typedef struct {
    unsigned char pad0[0x8];
    void *unk8;
} Ov004Data02293ac8;

typedef struct {
    unsigned short unk0;
    unsigned short unk2;
} Ov004Data02208f68;

extern Ov004Data02293ac8 *data_ov004_02293ac8;
extern Ov004Data02208f68 data_ov004_02208f68;

extern void func_ov004_021fe178(void *obj, int index, int *a, int *b);
extern void func_ov004_021e3574(int count);
extern void func_ov004_02200acc(void *obj, void (*callback)(void *));
extern void func_ov004_021e34a4(void *obj);

void func_ov004_021e3500(void *obj) {
    int a;
    int b;

    func_ov004_021fe178(data_ov004_02293ac8->unk8, 0, &a, &b);
    b -= 4;
    func_ov004_021e3574(b);
    if (b > data_ov004_02208f68.unk2) {
        return;
    }
    func_ov004_021e3574(data_ov004_02208f68.unk2);
    func_ov004_02200acc(obj, func_ov004_021e34a4);
}
