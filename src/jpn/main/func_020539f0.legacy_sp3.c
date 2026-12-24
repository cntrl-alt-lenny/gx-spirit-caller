typedef struct {
    int x0;
    char _pad4[0x48];
    int x4c;
    int x50;
} State;

extern State data_0219e394;
extern char data_0219e398[];
extern char data_0219e3a0[];
extern int func_02054c34(int a, void *b, int c, int d, void *e, int f);
extern int Gs_GetMilliseconds(void);

void func_020539f0(void) {
    func_02054c34(data_0219e394.x0, data_0219e3a0, data_0219e394.x4c, 0, data_0219e398, 8);
    data_0219e394.x50 = Gs_GetMilliseconds();
}
