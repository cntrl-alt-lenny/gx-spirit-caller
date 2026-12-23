extern void *func_0209bfd8(void);
extern int func_02090780(void);
/* The original calls these thunks with only r0 initialized. */
extern int func_0209bef0();
extern int func_0209bee0();
extern void func_020907d8(int);
extern int func_0209c6e8(int,int,int,int,int,int,int,int,int);
extern void *func_02007214(void);
extern void func_02020fb4(void);
extern int data_02104e5c[];

int func_02009610(void) {
    int id;
    if (func_0209bfd8()) {
        id = func_02090780();
        if (id != -3) {
            unsigned int a;
            func_0209bef0((unsigned short)id);
            if ((data_02104e5c[1] |= !func_0209c6e8(0, (int)(char *)&a, 4, 0, 0, 0, 6, 1, 0)) == 0) {
                a = 0;
                data_02104e5c[1] |= !func_0209c6e8((int)&a, 0x8000, 4, 0, 0, 0, 7, 10, 2);
            }
            func_0209bee0(id & 0xffff);
            func_020907d8((unsigned int)id << 16 >> 16);
        }
    }
    if (func_02007214()) func_02020fb4();
    return data_02104e5c[1] == 0;
}
