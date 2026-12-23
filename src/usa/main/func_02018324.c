extern char *GetSystemWork(void);
/* These forwarders preserve the return value consumed by this caller. */
extern int func_02013990(void);
extern int func_020190b8(void);
extern unsigned short func_02019000(void);
extern unsigned int func_020195b8(void);
extern void func_0201960c(unsigned int value);
extern int func_02019630(void);
extern void func_0201aa7c(int id);
extern void func_0201aab4(int unused0);
extern void func_0201b6c8(int arg);
extern void func_0201b774(void);
extern unsigned int func_0201b7a0(void *obj);
extern unsigned func_ov000_021ae3a0(void);
struct Bits { unsigned int b0:1; unsigned int b1:1; };
void func_02018324(int *o) {
    char *w = GetSystemWork();
    int x;
    if (((struct Bits *)(w + 0x8d8))->b0 == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        switch (*(int *)(w + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(w + 0x924) = 5;
        case 5:
            if (func_020190b8() == 0) return;
            if (func_02019000() < *(unsigned int *)(w + 0x8dc) + 1) return;
            if (func_02013990() != 5) return;
            o[2] = 0x002c0100;
            func_0201aa7c(0x7b);
            *(int *)(w + 0x900) |= 0x1000000;
            break;
        case 4:
            if (func_0201b7a0(o) != 3) return;
            if (func_02019630() != 0x7b) return;
            o[2] = 0x002c0101;
            x = *(int *)(w + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(w + 0x8e0) = x;
            break;
        case 3:
            if (((struct Bits *)(w + 0x8e0))->b0 != 0) return;
            if (func_020195b8() == 0) {
                o[2] = 0x002c0105;
                if (((struct Bits *)(w + 0x8e0))->b1 == 0) --*(int *)(w + 0x924);
                func_0201b774();
            } else {
                o[2] = 0x002c0103;
            }
            break;
        case 2:
            o[2] = 0x002c0104;
            if (((struct Bits *)(w + 0x8e0))->b1 == 0) {
                *(int *)(w + 0x920) = 1;
                *(int *)(w + 0x924) = 5;
            }
            if (((struct Bits *)(w + 0x8e0))->b1 == 0) func_0201960c(0);
            break;
        }
        break;
    case 2:
        if (func_0201b7a0(o) != 3) return;
        if (func_02019630() != 0x7b) return;
        o[2] = 0x002c0200;
        if (((struct Bits *)(w + 0x8e0))->b1 == 0) func_0201960c(0);
        break;
    case 3:
        switch (*(int *)(w + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (func_0201b7a0(o) != 3) return;
            if (func_02019630() != 0x7b) return;
            o[2] = 0x002c0300;
            x = *(int *)(w + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(w + 0x8e0) = x;
            break;
        case 3:
            if (func_ov000_021ae3a0() == 2) {
                *(int *)(w + 0x91c) = 0x2c;
                *(int *)(w + 0x920) = 3;
                *(int *)(w + 0x924) = 1;
                *(int *)(w + 0x8e0) |= 4;
                func_0201960c(0);
                return;
            }
            if (((struct Bits *)(w + 0x8e0))->b0 != 0) return;
            if (func_020195b8() == 0) {
                o[2] = 0x002c0304;
                if (((struct Bits *)(w + 0x8e0))->b1 == 0) --*(int *)(w + 0x924);
                func_0201b774();
                *(int *)(w + 0x900) &= ~0x1000000;
                func_0201aab4(0x7b);
                func_0201b6c8(8);
                func_0201b6c8(12);
                func_0201b6c8(10);
                func_0201b6c8(11);
            } else {
                o[2] = 0x002c0302;
            }
            break;
        case 2:
            o[2] = 0x002c0303;
            if (((struct Bits *)(w + 0x8e0))->b1 == 0) {
                *(int *)(w + 0x920) = 3;
                *(int *)(w + 0x924) = 5;
            }
            if (((struct Bits *)(w + 0x8e0))->b1 == 0) func_0201960c(0);
            break;
        }
        break;
    }
}
