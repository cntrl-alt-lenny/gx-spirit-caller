extern void Fill32(int value, void *dest, int count);
extern void func_ov011_021cc0d0(void);
extern void func_ov011_021cc1b8(void);
extern void func_ov011_021d1370(void *selfv, int mode);
typedef struct {
    char pad[0x19c];
    unsigned int count:8;
    unsigned int active:1;
    unsigned int rest:23;
} State;
extern State data_ov011_021d4580;
void func_ov011_021d0aec(void *selfv) {
    char *self = selfv;
    Fill32(0, self, 0x28);
    *(void (**)(void))(self + 0x1c) = func_ov011_021cc0d0;
    *(void (**)(void))(self + 0x20) = func_ov011_021cc1b8;
    *(unsigned int *)(self + 0x18) |= 0xe0;
    if (data_ov011_021d4580.active) return;
    data_ov011_021d4580.active = 1;
    func_ov011_021d1370(self, 1);
}
