typedef struct {
    void *unk_0;
    int unk_4;
} Ov004Obj_02293b18;

extern Ov004Obj_02293b18 *data_ov004_02293b18;

extern void func_ov004_02200aa0(int a, int b);
extern void func_ov004_02200310(void *p);
extern void func_ov004_021ff92c(Ov004Obj_02293b18 **p);

void func_ov004_021e4030(void)
{
    if (data_ov004_02293b18 == 0) {
        return;
    }
    func_ov004_02200aa0(0, data_ov004_02293b18->unk_4);
    func_ov004_02200310(data_ov004_02293b18->unk_0);
    func_ov004_021ff92c(&data_ov004_02293b18);
}
