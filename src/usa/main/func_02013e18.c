extern char *GetSystemWork(void);
/* These existing void forwarders preserve the result in r0 read by this caller. */
extern int func_02013980(void);
extern int func_02013990(void);
extern int func_020190b8(void);
extern int func_020190c8(void);
extern void func_02018a04(unsigned int value);
extern void func_02018a30(void);
extern int Duelist_GetRecord(int a0, int a1);
extern unsigned int func_020195b8(void);
extern int func_02019668(void);
extern void func_0201b774(void);
extern unsigned int func_0201b7a0(void *obj);
struct Bit0 { unsigned int b:1; };
void func_02013e18(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if (Duelist_GetRecord(13, 0) <= 0) return;
        if (Duelist_GetRecord(14, 0) <= 0) return;
        if (func_020190c8() == 0) return;
        if (func_02013990() == 5) o[2] = 0x40100;
        return;
    case 2: o[2] = 0x40200; return;
    case 3: o[2] = 0x40300; return;
    case 4: o[2] = 0x40400; return;
    case 5:
        if (func_0201b7a0(o) != 4) return;
        if (func_02013980() != 2) return;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        o[2] = 0x40500;
        func_02018a04(19);
        return;
    case 6:
        if (func_02019668() == 0x42) o[2] = 0x40600;
        return;
    case 7:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (func_02019668() != 0x40) return;
            o[2] = 0x40700;
            func_02018a30();
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (func_020195b8() == 0) { o[2] = 0x40701; return; }
            else { o[2] = 0x40702; return; }
            return;
        case 2:
            o[2] = 0x40703;
            *(unsigned int *)(sw + 0x900) &= ~0x1000000;
            return;
        }
        break;
    case 8:
        if (func_0201b7a0(o) == 4) o[2] = 0x40800;
        return;
    case 9:
        if (func_020190b8() == 0) return;
        if (func_02013990() != 5) return;
        o[2] = 0x40900;
        func_0201b774();
        return;
    }
}



