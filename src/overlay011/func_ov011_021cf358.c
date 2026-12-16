extern int func_0201bf04(char *a);
extern char *func_0201c6a0(void);
extern char *func_02018b94(void);
extern void func_ov000_021b12a4(int a);
extern unsigned int func_02019124(void);
extern int func_ov011_021d1f9c(int a0, int a1, int a2);
extern char data_ov011_021d4218[];
typedef struct {
    char pad[0x2a4];
    unsigned int unused0 : 5;
    unsigned int a : 4;
    unsigned int unused1 : 4;
    unsigned int b : 4;
    unsigned int unused2 : 15;
} State;
extern State data_ov011_021d4000;
int func_ov011_021cf358(void) {
    unsigned int value;
    func_0201bf04(data_ov011_021d4218);
    func_0201c6a0();
    func_ov000_021b12a4(*(int *)func_02018b94());
    value = func_02019124();
    return func_ov011_021d1f9c(data_ov011_021d4000.a, data_ov011_021d4000.b, value);
}
