typedef struct { unsigned char pad[0xf4]; int values[32]; } Context;
extern void *DwcMatch_GetWork(void);
extern int func_0204b134(int in, int flag);
extern int func_02046b3c(int key);
extern int DwcMatch_SendMatchCommand(int type, int b, int c, int d, int *values, int count);
extern int DwcMatch_CheckCommandResult(int);

int func_0204bc4c(int mask) {
    int other[32];
    int selected[32];
    int n_other = 0;
    int n_selected = 0;
    int i;
    for (i = 1; i <= *(unsigned char *)((char *)DwcMatch_GetWork() + 0xd); i++) {
        if (mask & (1 << *(unsigned char *)((char *)DwcMatch_GetWork() + i + 0x2d0))) {
            selected[n_selected] = ((Context *)DwcMatch_GetWork())->values[i]; n_selected++;
        } else {
            other[n_other] = ((Context *)DwcMatch_GetWork())->values[i]; n_other++;
        }
    }
    for (i = 0; i < n_selected; i++) {
        if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(16, selected[i], 0, 0, other, n_other)) != 0) return 0;
    }
    *(unsigned char *)((char *)DwcMatch_GetWork() + 0x1a8) = 2;
    for (i = 0; i < n_other; i++) {
        int slot = func_0204b134(other[i], 0);
        if (slot != 255) func_02046b3c(slot);
    }
    *(unsigned char *)((char *)DwcMatch_GetWork() + 0x1a8) = 0;
    return 1;
}


