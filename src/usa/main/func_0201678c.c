extern char *GetSystemWork(void);
/* These forwarders preserve r0, which the original caller consumes. */
extern int func_02013990(void);
extern int func_020190b8(void);
extern unsigned int func_020195b8(void);
extern int func_02019630(void);
extern int func_02019668(void);
extern void func_0201aa7c(int id);
extern void func_0201aab4(int unused0);
extern void func_0201ab70(int n);
extern void func_0201ab94(int n);
extern void func_0201b774(void);
extern unsigned int func_0201b7a0(void *obj);
struct Bit0 { unsigned int b : 1; };
void func_0201678c(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (func_020190b8() == 0) return;
        if (func_02013990() != 5) return;
        *(int *)((char *)o + 8) = 0x001c0100;
        func_0201aa7c(0x78);
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 2:
        if (func_0201b7a0(o) != 3) return;
        if (func_02019630() != 0x78) return;
        *(int *)((char *)o + 8) = 0x001c0200;
        func_0201aab4(0x78);
        return;
    case 3:
        if (func_0201b7a0(o) == 5)
            *(int *)((char *)o + 8) = 0x001c0300;
        return;
    case 4:
        *(int *)((char *)o + 8) = 0x001c0400;
        return;
    case 5:
        *(int *)((char *)o + 8) = 0x001c0500;
        return;
    case 6:
        *(int *)((char *)o + 8) = 0x001c0600;
        *(int *)(w + 0x900) &= ~0x1000000;
        return;
    case 7:
        if (func_0201b7a0(o) != 8) return;
        *(int *)((char *)o + 8) = 0x001c0700;
        func_0201ab70(7);
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 8:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (func_02019630() != 0x65) return;
            if (func_02019668() != 7) return;
            *(int *)((char *)o + 8) = 0x001c0800;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (func_020195b8() == 0) {
                *(int *)((char *)o + 8) = 0x001c0801;
                return;
            } else {
                *(int *)((char *)o + 8) = 0x001c0802;
                return;
            }
        case 2:
            *(int *)((char *)o + 8) = 0x001c0803;
            func_0201b774();
            *(int *)(w + 0x900) &= ~0x1000000;
            func_0201ab94(7);
            return;
        }
        return;
    }
}
