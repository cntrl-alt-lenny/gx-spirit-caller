extern char *GetSystemWork(void);
/* Forwarders leave results in r0 which this caller consumes. */
extern int func_02013980(void);
extern int func_02013990(void);
extern int func_020190b8(void);
extern void func_02018a04(unsigned int value);
extern void func_02018a30(void);
extern unsigned short func_02019000(void);
extern unsigned int func_020195b8(void);
extern int func_02019630(void);
extern int func_02019668(void);
extern void func_0201aa7c(int id);
extern void func_0201aab4(int unused0);
extern void func_0201ab70(int n);
extern void func_0201ab94(int n);
extern void func_0201b6c8(int arg);
extern void func_0201b6f0(int a0);
extern void func_0201b774(void);
extern unsigned int func_0201b7a0(void *obj);
struct Bit0 { unsigned int b : 1; };
void func_020163cc(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (func_020190b8() == 0) return;
        if ((unsigned int)func_02019000() < (unsigned int)(*(int *)(w + 0x8dc) + 2)) return;
        if (func_02013990() != 5) return;
        *(int *)((char *)o + 8) = 0x001a0100;
        func_0201aa7c(0x78);
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 2:
        if (func_0201b7a0(o) != 3) return;
        if (func_02019630() != 0x78) return;
        *(int *)((char *)o + 8) = 0x001a0200;
        func_0201aab4(0x78);
        func_02018a04(0x13);
        return;
    case 3:
        if (func_02013980() == 2) func_0201ab70(1);
        else func_0201ab94(1);
        if (func_02019630() != 0x65) return;
        if (func_02019668() != 1) return;
        if (func_02013980() != 2) return;
        *(int *)((char *)o + 8) = 0x001a0300;
        func_0201ab94(1);
        func_0201b774();
        *(int *)(w + 0x900) &= ~0x1000000;
        func_02018a30();
        func_0201b6c8(8);
        return;
    case 4:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (func_02019630() != 0x6d) return;
            if ((unsigned int)func_02019000() < (unsigned int)(*(int *)(w + 0x8dc) + 1)) return;
            if (func_02013980() != 2) return;
            *(int *)((char *)o + 8) = 0x001a0400;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (func_020195b8() == 0) {
                *(int *)((char *)o + 8) = 0x001a0401;
                return;
            } else {
                *(int *)((char *)o + 8) = 0x001a0402;
                return;
            }
            return;
        case 2:
            *(int *)((char *)o + 8) = 0x001a0403;
            func_0201b774();
            func_0201b6f0(8);
            return;
        }
        return;
    }
}

