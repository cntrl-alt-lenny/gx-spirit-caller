typedef struct {
    char unk_00[0x34];
    unsigned long *unk_34;
} Ov004State_02293b20;

extern Ov004State_02293b20 *data_ov004_02293b20;
extern void func_ov004_021e6508(int index, int y);
extern void func_ov004_021e615c(void);
extern void func_ov004_02200acc(void *obj, void (*callback)(void));

static inline void GetObjPosition(unsigned long *obj, unsigned long *x, unsigned long *y) {
    *x = (*obj & 0x01ff0000) >> 16;
    *y = *obj & 0xff;
}

void func_ov004_021e61d4(void *obj) {
    int x;
    int y;

    GetObjPosition(data_ov004_02293b20->unk_34, (unsigned long *)&x, (unsigned long *)&y);
    y += 0xc;
    func_ov004_021e6508(3, y);
    if (y >= 0xc0) {
        func_ov004_02200acc(obj, func_ov004_021e615c);
    }
}
