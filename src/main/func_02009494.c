extern void *func_0209c0cc(void);
extern int func_02090868(void);
extern int func_02007240(void *a, void *b);
/* The original passes only the ID in r0 to both thunks. */
extern int func_0209bfe4();
extern int func_0209bfd4();
extern void func_020908c0(int);
extern int func_0209c7dc(int, int, int, int, int, int, int, int, int);
extern void *func_02007230(void);
extern void func_02021008(void);
extern int data_02104f3c[];

int func_02009494(void *p) {
    int id;
    unsigned int header[2];
    unsigned int a;

    if (func_0209c0cc()) {
        id = func_02090868();
        if (id != -3) {
            header[0] = 0x59474652;
            header[1] = func_02007240(p, (void *)0x13b0);
            func_0209bfe4((unsigned short)id);
            if ((data_02104f3c[1] |= !func_0209c7dc(0, (int)(char *)&a, 4, 0, 0, 0, 6, 1, 0)) == 0) {
                if ((data_02104f3c[1] |= !func_0209c7dc((int)header, 0x8000, 8, 0, 0, 0, 7, 10, 2)) == 0) {
                    data_02104f3c[1] |= !func_0209c7dc((int)p, 0x8008, 0x13b0, 0, 0, 0, 7, 10, 2);
                }
            }
            func_0209bfd4(id & 0xffff);
            func_020908c0((unsigned int)id << 16 >> 16);
        }
    }
    if (func_02007230()) func_02021008();
    return data_02104f3c[1] == 0;
}
