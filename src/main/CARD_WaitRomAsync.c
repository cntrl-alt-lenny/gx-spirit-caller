/* CARD_WaitRomAsync: minimal pass-through thunk to CARDi_WaitAsync. */

extern void CARDi_WaitAsync(void *p);

void CARD_WaitRomAsync(void *p) {
    CARDi_WaitAsync(p);
}
