typedef struct {
    int x0;
    char pad[0x4c];
    unsigned int x50;
    int x54;
} State;
extern State data_0219e394;
extern int data_0219e310;
extern int func_0205383c(signed char *name, int len, unsigned char *hdr, int *out);
extern void func_020539f0(void);
extern int func_02054ca0(int a, int b, int c, int d, unsigned char *e, int *f);
extern int Gs_CloseSocket(int socket);
extern int Gs_IsSocketReadable(int a0);
extern int Gs_GetMilliseconds(void);
int func_02053700(void) {
    signed char name[0x40];
    unsigned char hdr[8];
    int size = 8;
    int flags;
    if (data_0219e394.x0 == -1) {
        data_0219e310 = 1;
        return 1;
    }
    if (Gs_IsSocketReadable(data_0219e394.x0)) {
        int len = func_02054ca0(data_0219e394.x0, (int)name, 0x40, 0, hdr, &size);
        if (func_0205383c(name, len, hdr, &flags) == 0) {
            Gs_CloseSocket(data_0219e394.x0);
            if (flags & 1) data_0219e310 = 2;
            else if (flags & 2) data_0219e310 = 3;
            else data_0219e310 = 1;
            return data_0219e310;
        }
    }
    if ((unsigned int)Gs_GetMilliseconds() > data_0219e394.x50 + 0x7d0) {
        if (data_0219e394.x54 == 1) {
            Gs_CloseSocket(data_0219e394.x0);
            data_0219e310 = 1;
            return 1;
        }
        func_020539f0();
        data_0219e394.x54++;
    }
    return 0;
}



