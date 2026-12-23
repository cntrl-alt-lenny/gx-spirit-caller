typedef struct {
    void *objs0[4];
    void *objs10[10];
    void *objs38[2];
    void *objs40[2];
    void *objs48[4];
} Work;

extern Work *data_ov004_02293b20;

extern void func_ov004_021fe484(void *obj);
extern void func_ov004_021ff314(void *obj);
extern void func_ov004_021ff92c(void *ptr);
extern void func_ov004_02200310(void *obj);
extern void func_ov004_02200aac(int idx, void *obj);

void func_ov004_021e5fa8(void *task)
{
    int i;

    func_ov004_02200aac(0, task);
    for (i = 0; i < 4; i++) {
        func_ov004_021fe484(data_ov004_02293b20->objs48[i]);
        func_ov004_021ff314(data_ov004_02293b20->objs0[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov004_021fe484(data_ov004_02293b20->objs40[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov004_02200310(data_ov004_02293b20->objs38[i]);
    }
    for (i = 0; i < 10; i++) {
        func_ov004_02200310(data_ov004_02293b20->objs10[i]);
    }
    func_ov004_021ff92c(&data_ov004_02293b20);
}
