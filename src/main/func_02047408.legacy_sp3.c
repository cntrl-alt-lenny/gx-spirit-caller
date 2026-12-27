/* func_02047408: teardown sequence. If *gDwcControl is set, clears a
 * handful of its fields (calling a cleanup function first whenever the
 * field being cleared is itself nonzero), fires several unconditional
 * cleanup calls, then clears gDwcControl itself. sub sp,#4 + fused
 * pop{pc} -> legacy_sp3 tier.
 */
struct Ctx02047408 {
    int f0;                  /* +0x0 */
    char _pad0[0x1c - 0x4];
    int f1c;                    /* +0x1c */
    char _pad1[0x364 - 0x20];
    int f364;                      /* +0x364 */
    char _pad2[0x36c - 0x368];
    unsigned char f36c;               /* +0x36c */
    char _pad3[0x438 - 0x36d];
    int f438;                            /* +0x438 */
};

extern struct Ctx02047408 *gDwcControl;

extern void func_02048050(void);
extern void func_02048f98(void);
extern void func_0204f798(void);
extern void func_02052384(void);
extern int Gp_SetCallback(void *pp, int index, int c, int d);
extern int func_02055fec(void *a);
extern void func_02056038(void *pp);
extern void func_02060f50(void);
extern void func_020627d8(int);
extern void GsNat_FreeNegotiations(void);
extern void func_02067354(int);
extern void GsBrowser_FreeBrowser(int self);

void func_02047408(void)
{
    if (gDwcControl == 0) {
        return;
    }

    if (gDwcControl->f364 != 0) {
        func_02067354(gDwcControl->f364);
        gDwcControl->f364 = 0;
    }

    gDwcControl->f36c = 0;
    if (gDwcControl->f438 != 0) {
        GsBrowser_FreeBrowser(gDwcControl->f438);
        gDwcControl->f438 = 0;
    }

    GsNat_FreeNegotiations();
    func_02060f50();

    if (gDwcControl->f1c != 0) {
        Gp_SetCallback(&gDwcControl->f1c, 0, 0, 0);
        Gp_SetCallback(&gDwcControl->f1c, 3, 0, 0);
        Gp_SetCallback(&gDwcControl->f1c, 1, 0, 0);
        Gp_SetCallback(&gDwcControl->f1c, 2, 0, 0);
        func_02055fec(&gDwcControl->f1c);
        func_02056038(&gDwcControl->f1c);
        gDwcControl->f1c = 0;
    }

    func_02048050();
    func_02048f98();
    func_0204f798();
    func_02052384();

    if (gDwcControl->f0 != 0) {
        func_020627d8(gDwcControl->f0);
        gDwcControl->f0 = 0;
    }

    gDwcControl = 0;
}
