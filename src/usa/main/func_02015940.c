extern char *GetSystemWork(void);
/* The original consumes r0 although the existing forwarder is typed void. */
extern int func_02013980(void);
extern unsigned short func_02019000(void);
extern unsigned int func_020195b8(void);
extern void func_0201960c(unsigned int value);
extern int func_02019630(void);
extern int func_02019668(void);
extern void func_0201ab70(int n);
extern void func_0201ab94(int n);
extern void func_0201b774(void);
extern unsigned int func_0201b7a0(void *obj);

struct Bits { unsigned int b0:1; unsigned int b1:1; };

void func_02015940(int *o) {
    char *sw = GetSystemWork();
    int x;
    if (((struct Bits *)(sw + 0x8d8))->b0 == 0) return;
    if (*(int *)(sw + 0x920) != 1) return;
    switch (*(int *)(sw + 0x924)) {
    case 0: break;
    case 1:
        *(int *)(sw + 0x924) = 5;
    case 5:
        if (func_0201b7a0(o) != 4) return;
        if (func_02013980() != 2) return;
        if ((unsigned int)func_02019000() < (unsigned int)(*(int *)(sw + 0x8dc) + 2)) return;
        o[2] = 0x00140100;
        func_0201ab70(5);
        x = *(int *)(sw + 0x900);
        x |= 0x1000000;
        *(int *)(sw + 0x900) = x;
        break;
    case 4:
        if (func_02019630() != 0x65) return;
        if (func_02019668() != 5) return;
        o[2] = 0x00140101;
        x = *(int *)(sw + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)(sw + 0x8e0) = x;
        break;
    case 3:
        if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
        if (func_020195b8() == 0) {
            o[2] = 0x00140104;
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                *(int *)(sw + 0x924) = *(int *)(sw + 0x924) - 1;
            }
            func_0201b774();
            func_0201ab94(5);
            x = *(int *)(sw + 0x900);
            x &= ~0x1000000;
            *(int *)(sw + 0x900) = x;
        } else {
            o[2] = 0x00140102;
        }
        break;
    case 2:
        o[2] = 0x00140103;
        if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
            *(int *)(sw + 0x920) = 1;
            *(int *)(sw + 0x924) = 5;
        }
        if (((struct Bits *)(sw + 0x8e0))->b1 != 0) return;
        func_0201960c(0);
        break;
    }
}
