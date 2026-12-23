extern char *GetSystemWork(void);
/* The void forwarder leaves its final callee result in r0, tested here. */
extern int func_02013980(void);
extern void func_02018a04(unsigned int value);
extern void func_02018a30(void);
extern unsigned short func_02019000(void);
extern int Duelist_GetRecord(int a0, int a1);
extern unsigned int func_020195b8(void);
extern void func_0201960c(unsigned int value);
extern int func_02019630(void);
extern int func_02019668(void);
extern void func_0201ab70(int n);
extern void func_0201ab94(int n);
extern void func_0201b774(void);
extern unsigned int func_0201b7a0(void *obj);
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_02014038(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if ((unsigned int)func_02019000() < (unsigned int)(*(int *)(sw + 0x8dc) + 3)) return;
        if (Duelist_GetRecord(0x42, 0) < 2) return;
        if (Duelist_GetRecord(0x41, 0) < 2) return;
        if (func_0201b7a0(o) != 4) return;
        if (func_02013980() != 2) return;
        func_0201ab70(1);
        o[2] = 0x50100;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        func_02018a04(19);
        return;
    case 2:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (func_02019630() != 0x65) return;
            if (func_02019668() != 1) return;
            o[2] = 0x50200;
            func_02018a30();
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (func_020195b8() == 0) {
                o[2] = 0x50204;
                if (((struct Bit1 *)(sw + 0x8e0))->b == 0) --*(int *)(sw + 0x924);
                func_0201b774();
                *(unsigned int *)(sw + 0x900) &= ~0x1000000;
                func_0201ab94(1);
            } else {
                o[2] = 0x50202;
            }
            return;
        case 2:
            o[2] = 0x50203;
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
                *(int *)(sw + 0x920) = 2;
                *(int *)(sw + 0x924) = 5;
            }
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) func_0201960c(0);
            func_02018a04(19);
            return;
        }
        break;
    case 3:
        o[2] = 0x50300;
        return;
    case 4:
        if (Duelist_GetRecord(8, 0) < 2) return;
        if (Duelist_GetRecord(9, 0) < 2) return;
        if (func_0201b7a0(o) != 4) return;
        o[2] = 0x50400;
        func_0201b774();
        return;
    }
}
