/* Vram_BeginSubSpritePaletteLoad: StyleA thunk — global = helper(). (.legacy.c sp2p3) */
extern int GX_ResetBankForSubOBJExtPltt(void);
extern int gGxSubObjExtPlttLoadBank;
void Vram_BeginSubSpritePaletteLoad(void) {
    gGxSubObjExtPlttLoadBank = GX_ResetBankForSubOBJExtPltt();
}
