extern char *GetSystemWork(void);
extern void func_02018a04(unsigned int value);
extern void func_02018a30(void);
extern unsigned int func_020195b8(void);
extern int func_02019630(void);
/* Assembly implementation consumes r0 despite its void parameter list. */
extern void func_0201aab4(int value);
extern void func_0201b6c8(int arg);
extern void func_0201b6f0(int a0);
extern void func_0201b774(void);
extern unsigned int func_0201b7a0(void *obj);

struct Bit0 { unsigned int b : 1; };

void func_02016b2c(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (func_0201b7a0(o) != 3) return;
        if (func_02019630() != 0x7a) return;
        *(int *)((char *)o + 8) = 0x001e0100;
        func_0201aab4(0x7a);
        return;
    case 2:
        if (func_0201b7a0(o) == 4)
            *(int *)((char *)o + 8) = 0x001e0200;
        return;
    case 3:
        *(int *)((char *)o + 8) = 0x001e0300;
        *(int *)(w + 0x900) |= 0x1000000;
        func_02018a04(0x14);
        func_0201b6c8(0xc);
        return;
    case 4:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (func_02019630() != 0x71) return;
            *(int *)((char *)o + 8) = 0x001e0400;
            func_02018a30();
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (func_020195b8() == 0) {
                *(int *)((char *)o + 8) = 0x001e0401;
                return;
            } else {
                *(int *)((char *)o + 8) = 0x001e0402;
                return;
            }
            return;
        case 2:
            *(int *)((char *)o + 8) = 0x001e0403;
            *(int *)(w + 0x900) &= ~0x1000000;
            func_0201b774();
            func_0201b6f0(0xc);
            return;
        }
        return;
    }
}

