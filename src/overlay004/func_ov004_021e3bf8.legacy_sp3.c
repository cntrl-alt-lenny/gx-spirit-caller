extern void **data_ov004_02293b10;

extern void func_ov004_021e3bb8(void);
extern void *func_ov004_021fe7a8(int screen, int id, int flag);
extern void func_ov004_021fe1b0(void *obj, int index, int priority);
extern void func_ov004_021fe224(void *obj, int index, int x, int y);

void func_ov004_021e3bf8(int x0, int x1, int y0, int y1)
{
    int id = 6;
    int i;

    func_ov004_021e3bb8();
    for (i = 0; i < 4; i++, id++) {
        data_ov004_02293b10[i] = func_ov004_021fe7a8(0, id, 1);
        func_ov004_021fe1b0(data_ov004_02293b10[i], -1, 1);
    }
    func_ov004_021fe224(data_ov004_02293b10[0], -1, x0, y0);
    func_ov004_021fe224(data_ov004_02293b10[1], -1, x1, y0);
    func_ov004_021fe224(data_ov004_02293b10[2], -1, x0, y1);
    func_ov004_021fe224(data_ov004_02293b10[3], -1, x1, y1);
}
