extern char gCartridgeState[];
extern int data_021a8a00;
extern int data_021a8a20;
extern void CARDi_InitCommon(void);
extern int CARDi_GetRomAccessor(void);
extern void CARD_InitPulledOutCallback(void);

void CARD_Init(void) {
    char *base = gCartridgeState;

    if (*(int *)(base + 0x114) != 0) {
        return;
    }
    *(int *)(base + 0x114) = 1;
    *(int *)(base + 0x24) = 0;
    *(int *)(base + 0x20) = *(int *)(base + 0x24);
    *(int *)(base + 0x1c) = *(int *)(base + 0x20);
    *(int *)(base + 0x28) = -1;
    *(int *)(base + 0x38) = 0;
    *(int *)(base + 0x3c) = 0;
    data_021a8a00 = 0;
    CARDi_InitCommon();
    data_021a8a20 = CARDi_GetRomAccessor();
    CARD_InitPulledOutCallback();
}
