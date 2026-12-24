extern char gOsThreadInfo[];
extern int gOwnIpAddress;
extern int CPS_SocGetEport(void);

void func_02070e90(int a0, int a1, int a2) {
    char *obj = *(char **)(*(char **)(gOsThreadInfo + 4) + 0xa4);
    if (obj == 0) {
        return;
    }
    if (a2 == 0x7f000001) {
        a2 = gOwnIpAddress;
    }
    *(short *)(obj + 0x1a) = (short)a1;
    *(short *)(obj + 0x18) = *(unsigned short *)(obj + 0x1a);
    *(int *)(obj + 0x20) = a2;
    *(int *)(obj + 0x1c) = *(int *)(obj + 0x20);
    if (a0 != 0) {
        *(short *)(obj + 0xa) = (short)a0;
        return;
    }
    *(short *)(obj + 0xa) = (short)CPS_SocGetEport();
}
