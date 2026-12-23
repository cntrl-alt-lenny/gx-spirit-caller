extern void *func_02032638(void);
extern void func_02032f74(void *obj, int value);
extern void func_02032f90(void *obj, int value);
extern void func_02032fc8(void *obj, int value);
extern int func_020455d0(void);
extern void func_02093b08(void);
extern void func_ov004_021d37c4(void *p);
/* Original caller supplies a context pointer; existing callee C omits it. */
extern int func_ov004_021d3bac(void *context);
extern void func_ov004_021d3ce8(void);
extern int func_ov004_021d3cfc(void);
extern int func_ov004_021d3d04(int arg0);
extern int data_020fe388;
static inline unsigned int flag(void) {
    int result;
    if (*(unsigned int *)((char *)func_02032638() + 0xeac) & 1) result = 1; else result = 0;
    return result;
}
static inline void state(int *self, int value) {
    self[0xc] = value;
    self[0xe] = 1;
    self[0xf] = 0;
}
int func_ov004_021d5af0(void *self_) {
    int *self = self_;
    func_ov004_021d37c4(self);
    if (func_020455d0() == 4) {
        if (flag()) state(self, 0x18);
        else state(self, 0xf);
    } else {
        func_ov004_021d3bac(self);
        if (data_020fe388 < 0) {
            func_02093b08();
            return -1;
        }
        if (data_020fe388 == 3) state(self, 0);
        else state(self, 1);
        data_020fe388 = 0;
    }
    func_02032fc8(func_02032638(), (int)func_ov004_021d3ce8);
    func_02032f74(func_02032638(), (int)func_ov004_021d3cfc);
    func_02032f90(func_02032638(), (int)func_ov004_021d3d04);
    return 0;
}


