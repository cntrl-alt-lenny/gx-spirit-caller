extern void *DwcMatch_GetWork(void);
extern int func_0204c04c(void);
extern void func_0204c120(void);
extern void *func_0204ce3c(int a0);
extern int DwcMatch_CheckCommandResult(int a0);
extern void Gt2_CloseAllConnections(int *p);
extern void GsNat_CancelNegotiation(int handle);

#define WORD(off) (*(int *)((char *)DwcMatch_GetWork() + (off)))
#define BYTE(off) (*(unsigned char *)((char *)DwcMatch_GetWork() + (off)))

void func_0204c1e0(void) {
    WORD(0x20c) = 0;
    if (WORD(0x1a0) == 2) {
        func_0204c120();
        return;
    }
    BYTE(0x1a9) = 1;
    if (BYTE(0x15) == 3) {
        BYTE(0x1a9) = 1;
        if (BYTE(0xd) != 0) {
            Gt2_CloseAllConnections(**(int ***)((char *)DwcMatch_GetWork() + 4));
        } else {
            if (DwcMatch_CheckCommandResult((int)func_0204ce3c(WORD(0xf4))) != 0) return;
        }
        func_0204c120();
        return;
    }
    if (WORD(0x1a0) == 4 || WORD(0x1a0) == 5 || WORD(0x1a0) == 6 ||
        WORD(0x1a0) == 7 || WORD(0x1a0) == 0xb || WORD(0x1a0) == 0xc) {
        if (WORD(0x204) != 0) {
            if (DwcMatch_CheckCommandResult((int)func_0204ce3c(WORD(0xf4))) != 0) return;
        }
        if (DwcMatch_CheckCommandResult(func_0204c04c()) != 0) return;
    }
    if (WORD(0x19c) != 0) {
        GsNat_CancelNegotiation(WORD(0x19c));
        WORD(0x19c) = 0;
    }
    if (BYTE(0xd) != 0) {
        BYTE(0x1a9) = 1;
        Gt2_CloseAllConnections(**(int ***)((char *)DwcMatch_GetWork() + 4));
    }
    func_0204c120();
}
