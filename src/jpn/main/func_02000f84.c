typedef struct {
    char pad[0xb64];
    int state;
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
} State_02000f84;

extern State_02000f84 data_02103fcc;
extern char data_02102b80[];
extern int func_02000c4c(int idx);

void func_02000f84(void) {
    data_02103fcc.state++;
    *(int *)data_02102b80 = func_02000c4c(data_02103fcc.state);
    data_02103fcc.f6c = 0;
    data_02103fcc.f70 = 0;
    data_02103fcc.f74 = 0;
    data_02103fcc.f78 = 0;
}
