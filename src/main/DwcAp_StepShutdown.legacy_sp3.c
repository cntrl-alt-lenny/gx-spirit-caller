/* DwcAp_StepShutdown: snapshot DwcAp_GetState's byte state; 0 or 0x12 just
 * resets it (DwcAp_FreeWorkBlocks) and returns 1; otherwise runs the state
 * machine step (DwcAp_AdvanceShutdown, my own DwcAp_AdvanceShutdown.c) and reports the
 * (possibly updated) byte via DwcAp_SetState, returning 0. */
extern unsigned int DwcAp_GetState(void);
extern void DwcAp_FreeWorkBlocks(void);
extern int  DwcAp_AdvanceShutdown(unsigned char *p);
extern void DwcAp_SetState(unsigned char level);

int DwcAp_StepShutdown(void) {
    unsigned char b = (unsigned char)DwcAp_GetState();
    if (b == 0 || b == 0x12) {
        DwcAp_FreeWorkBlocks();
        return 1;
    }
    DwcAp_AdvanceShutdown(&b);
    DwcAp_SetState(b);
    return 0;
}
