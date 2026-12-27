extern void *DwcMatch_GetWork(void);
extern void GsBrowser_FreeBrowser(int self);
extern void GsNat_FreeNegotiations(void);
extern void DwcMatch_SetState(int state);
extern void Dwc_FreeMemory(int a, void *b, int c);
extern void func_0204b370(void);
extern void *data_0219dc90;

void func_0204f280(void) {
    void *tmp;

    if (DwcMatch_GetWork() == 0) {
        return;
    }

    if (*(int *)((char *)DwcMatch_GetWork() + 0xe4) != 0) {
        GsBrowser_FreeBrowser(*(int *)((char *)DwcMatch_GetWork() + 0xe4));
        *(int *)((char *)DwcMatch_GetWork() + 0xe4) = 0;
    }

    GsNat_FreeNegotiations();
    DwcMatch_SetState(0);

    tmp = data_0219dc90;
    if (tmp != 0) {
        Dwc_FreeMemory(4, tmp, 0);
        data_0219dc90 = 0;
    }

    func_0204b370();
    *(unsigned char *)((char *)DwcMatch_GetWork() + 0x18) = 1;
}
