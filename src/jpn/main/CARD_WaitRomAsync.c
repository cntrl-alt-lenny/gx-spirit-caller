/* CARD_WaitRomAsync: minimal pass-through thunk to CARDi_WaitAsync. */

extern int CARDi_WaitAsync(void);

void CARD_WaitRomAsync(void *p) {
    CARDi_WaitAsync();
}
