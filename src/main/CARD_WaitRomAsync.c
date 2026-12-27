extern int CARDi_WaitAsync(void);

void CARD_WaitRomAsync(void *p) {
    CARDi_WaitAsync();
}
