extern int func_0201bec4(char *a);
extern char *func_0201c64c(void);
extern char *func_02018b60(void);
extern void func_ov000_021b11b8(int a);
extern unsigned int func_020190f0(void);
extern int func_ov011_021d1eac(int a0, int a1, int a2);
extern char data_ov011_021d4138[];
typedef struct {
    char pad[0x2a4];
    unsigned int unused0 : 5;
    unsigned int a : 4;
    unsigned int unused1 : 4;
    unsigned int b : 4;
    unsigned int unused2 : 15;
} State;
extern State data_ov011_021d3f20;
int func_ov011_021cf294(void) {
    unsigned int value;
    func_0201bec4(data_ov011_021d4138);
    func_0201c64c();
    func_ov000_021b11b8(*(int *)func_02018b60());
    value = func_020190f0();
    return func_ov011_021d1eac(data_ov011_021d3f20.a, data_ov011_021d3f20.b, value);
}
