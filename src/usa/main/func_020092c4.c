extern void *func_0209bfd8(void);
extern int func_02090780(void);
/* The original calls these thunks with only r0 initialized. */
extern int func_0209bef0();
extern int func_0209bee0();
extern void func_020907d8(int);
extern int func_0209c6e8(int,int,int,int,int,int,int,int,int);
extern int func_02007224(void *a, void *b);
extern void func_02094500(void *, int, unsigned int);
extern void *func_02007214(void);
extern void func_02020fa4(void);
extern int data_02104e5c[];
extern unsigned int data_020c3f48;
typedef struct {
    char pad0[12];
    unsigned int value;
    char pad10[56];
    int active;
    char pad4c[8];
} Entry;
int func_020092c4(Entry *p) {
    int ok = 0;
    int id;
    unsigned int header[2];
    unsigned int max;
    int i;
    if (func_0209bfd8()) {
        id = func_02090780();
        if (id != -3) {
            func_0209bef0((unsigned short)id);
            data_02104e5c[1] |= !func_0209c6e8(0x8000, (int)header, 8, 0, 0, 0, 6, 1, 0);
            if (data_02104e5c[1] == 0 && header[0] == 0x59474652) {
                data_02104e5c[1] |= !func_0209c6e8(0x8008, (int)p, 0x13b0, 0, 0, 0, 6, 1, 0);
                if (header[1] == func_02007224(p, (void *)0x13b0))
                    ok = 1;
            }
            if (!ok) func_02094500(p, 0, 0x13b0);
            func_0209bee0(id & 0xffff);
            func_020907d8((unsigned int)id << 16 >> 16);
        }
    }
    if (func_02007214()) func_02020fa4();

    for (i = 0; i < 60; i++, p++) {
        if (p->active) {
            if (p->value > data_020c3f48) data_020c3f48 = p->value;
        }
    }
    if (data_02104e5c[1] == 0 && ok) return 1;
    return 0;
}




