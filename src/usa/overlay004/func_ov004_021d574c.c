struct func_02033488_struct;
typedef struct Obj02033554 Obj02033554;
extern void *func_02032638(void);
extern int func_02033438(struct func_02033488_struct *p);
extern int func_020334f4(void *p);
extern int func_020334fc(void *p);
extern void func_02033504(Obj02033554 *obj);
extern int func_020340c4(int p, int b);
extern int func_02034110(unsigned int x);
extern void func_ov004_021ce0dc(int idx);
extern void func_ov004_021d3a94(void *rec, int arg1, int arg2, int arg3, char *arg5);
extern void func_ov004_021d8be4(void *rec);
extern int data_ov004_0220b2a0[];
extern int data_ov004_02291388[];
extern int data_02103fcc[];

static inline unsigned int busy(void) {
    int result;
    if (data_ov004_02291388[0] != 0) result = 1; else result = 0;
    return result;
}
static inline void state(int *self, int value) {
    self[0xc] = value;
    self[0xe] = 1;
    self[0xf] = 0;
}
void func_ov004_021d574c(void *self_) {
    int *self = self_;
    int *global = data_ov004_0220b2a0;
    int a, b, flag;
    if (self[0xe] != 0) {
        self[0xe] = 0;
        flag = 1;
    } else flag = 0;
    if (flag) {
        a = func_020334fc(func_02032638());
        b = func_020334f4(func_02032638());
        self[0x12] = func_020340c4(a, b);
        if (global[0x19] != 0) {
            func_ov004_021d8be4(data_ov004_02291388);
            global[0x19] = 0;
        } else {
            func_ov004_021d3a94(self, b, 0, self[0x12], 0);
        }
    }
    flag = busy();
    if (flag) return;
    if (func_02034110(self[0x12]) != 0) {
        func_02033438(func_02032638());
        state(self, 0x29);
    } else {
        if (global[0x13] == 0) global[0x22] = -1;
        data_02103fcc[0x2eb] = -1;
        func_ov004_021ce0dc(0);
        func_ov004_021ce0dc(1);
        switch (func_020334fc(func_02032638())) {
        case 0: state(self, 0x18); break;
        case 1:
        case 2: state(self, 0x18); break;
        case 3: state(self, 0x22); break;
        case 4: break;
        case 5: break;
        case 6: state(self, 0x29); break;
        case 7: state(self, 0x28); break;
        }
    }
    func_02033504(func_02032638());
}

