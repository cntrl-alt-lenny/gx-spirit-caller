/* Vram_BeginSubBgPaletteLoad: StyleA thunk — global = helper(). (.legacy.c sp2p3) */
extern int GX_ResetBankForSubBGExtPltt(void);
extern int gGxSubBgExtPlttSavedBank;
void Vram_BeginSubBgPaletteLoad(void) {
    gGxSubBgExtPlttSavedBank = GX_ResetBankForSubBGExtPltt();
}
