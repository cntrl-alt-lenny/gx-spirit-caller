typedef struct {
    unsigned short count;
} state_0201ef3c_t;

typedef struct {
    char pad0[0xbc];
    state_0201ef3c_t *fbc;
    char pad1[0x28];
    state_0201ef3c_t *fe8;
    state_0201ef3c_t *fec;
    char pad2[0x160];
    void *f250;
} Ov011State;

extern Ov011State data_ov011_021d3f20;
extern void *data_ov011_021d4030[];
extern void *data_ov011_021d4098[];
extern void *data_ov011_021d4040[];
extern void *data_ov011_021d40a0[];
extern void *data_ov011_021d3fe4[];
extern void *data_ov011_021d4000[];
extern void func_02005898(void);
extern void func_ov000_021aad90(void);
extern void func_ov011_021ca2f4(void);
extern void func_ov000_021b3724(void *p);
extern void func_0201eee8(state_0201ef3c_t *p, void **tasks1, void **tasks2);
extern void func_ov000_021b0d2c(void);
extern void func_ov011_021d2cc8(void);
extern void func_0202c158(void);
extern void func_02001b84(void);
extern void func_02005c44(int kind);

void func_ov011_021d07c0(void) {
    func_02005898();
    func_ov000_021aad90();
    func_ov011_021ca2f4();
    func_ov000_021b3724(data_ov011_021d3f20.f250);
    func_0201eee8(data_ov011_021d3f20.fe8, data_ov011_021d4030, data_ov011_021d4098);
    func_0201eee8(data_ov011_021d3f20.fec, data_ov011_021d4040, data_ov011_021d40a0);
    func_0201eee8(data_ov011_021d3f20.fbc, data_ov011_021d3fe4, data_ov011_021d4000);
    func_ov000_021b0d2c();
    func_ov011_021d2cc8();
    func_0202c158();
    func_02001b84();
    func_02005c44(1);
    func_02005c44(2);
}
