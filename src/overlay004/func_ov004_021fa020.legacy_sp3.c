typedef unsigned char u8;
typedef unsigned long u32;

typedef struct {
    void *obj0;
    void *obj4;
    void *objs[2];
    void *unk10;
    u8 pad14[8];
    u8 mode;
} Work;

extern Work *data_ov004_02293c44;
extern u8 data_ov004_02209974[];

extern void func_ov004_021fe484(void *obj);
extern void func_ov004_021ff314(void *obj);
extern void func_ov004_021ff92c(void *ptr);
extern void func_ov004_02200aac(int idx, void *obj);

void func_ov004_021fa020(void *task)
{
    int i;

    *(volatile u32 *)0x4000000 &= ~0xe000;
    func_ov004_021fe484(data_ov004_02293c44->obj0);
    func_ov004_021fe484(data_ov004_02293c44->obj4);
    for (i = 0; i < data_ov004_02209974[data_ov004_02293c44->mode]; i++) {
        if (data_ov004_02293c44->objs[i]) {
            func_ov004_021fe484(data_ov004_02293c44->objs[i]);
        }
    }
    func_ov004_021ff314(data_ov004_02293c44->unk10);
    func_ov004_02200aac(1, task);
    func_ov004_021ff92c(&data_ov004_02293c44);
}
