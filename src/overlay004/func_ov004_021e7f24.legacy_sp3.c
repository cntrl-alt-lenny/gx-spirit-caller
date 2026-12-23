typedef struct {
    char pad_00[0x60];
    int unk_60;
} Unk02293b50;

typedef struct {
    char pad_00[8];
    int unk_08;
} Obj021e7f24;

extern Unk02293b50 *data_ov004_02293b50;
extern void func_ov004_021fdd38(int a);
extern void func_ov004_021fe96c(int a, Obj021e7f24 *obj);

void func_ov004_021e7f24(Obj021e7f24 *obj) {
    func_ov004_021fdd38(obj->unk_08);
    func_ov004_021fe96c(data_ov004_02293b50->unk_60, obj);
}
