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

extern Ov011State data_ov011_021d4000;
extern void *data_ov011_021d4110[];
extern void *data_ov011_021d4178[];
extern void *data_ov011_021d4120[];
extern void *data_ov011_021d4180[];
extern void *data_ov011_021d40c4[];
extern void *data_ov011_021d40e0[];
extern void func_020058b4(void);
extern void func_ov000_021aae70(void);
extern void func_ov011_021ca3d4(void);
extern void func_ov000_021b3810_unk(void *p);
extern void func_0201ef3c(state_0201ef3c_t *p, void **tasks1, void **tasks2);
extern void func_ov000_021b0e18(void);
extern void func_ov011_021d2db8(void);
extern void func_0202c1ac(void);
extern void func_02001ba4(void);
extern int func_02005c60(int kind);

void func_ov011_021d0884(void) {
    func_020058b4();
    func_ov000_021aae70();
    func_ov011_021ca3d4();
    func_ov000_021b3810_unk(data_ov011_021d4000.f250);
    func_0201ef3c(data_ov011_021d4000.fe8, data_ov011_021d4110, data_ov011_021d4178);
    func_0201ef3c(data_ov011_021d4000.fec, data_ov011_021d4120, data_ov011_021d4180);
    func_0201ef3c(data_ov011_021d4000.fbc, data_ov011_021d40c4, data_ov011_021d40e0);
    func_ov000_021b0e18();
    func_ov011_021d2db8();
    func_0202c1ac();
    func_02001ba4();
    func_02005c60(1);
    func_02005c60(2);
}
