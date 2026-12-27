typedef struct {
    int x0;
    char _pad4[0x48];
    int x4c;
    int x50;
} State;

extern State data_0219e474;
extern char data_0219e478[];
extern char data_0219e480[];
extern int Gs_SendDatagram(int sock, void *buf, int len, int flags, void *to, int tolen);
extern int Gs_GetMilliseconds(void);

void func_02053a64(void) {
    Gs_SendDatagram(data_0219e474.x0, data_0219e480, data_0219e474.x4c, 0, data_0219e478, 8);
    data_0219e474.x50 = Gs_GetMilliseconds();
}
