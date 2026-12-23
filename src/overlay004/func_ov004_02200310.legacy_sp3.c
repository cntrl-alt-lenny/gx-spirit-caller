typedef struct Oam {
    unsigned long attr01;
    unsigned short attr2;
    unsigned short affine;
} Oam;

typedef struct Pool {
    Oam oam[2][128];
    void *entries[2];
} Pool;

extern Pool *data_ov004_02293cb0;
extern void func_ov004_021fe96c(void *heap, void *ptr);

void func_ov004_02200310(Oam *obj) {
    int index = 0;

    obj->attr01 = (obj->attr01 & 0xc1fffcff) | 0x200;
    if (obj >= data_ov004_02293cb0->oam[1]) {
        index = 1;
    }
    func_ov004_021fe96c(data_ov004_02293cb0->entries[index], obj);
}
