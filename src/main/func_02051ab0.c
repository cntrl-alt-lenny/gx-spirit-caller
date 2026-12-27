extern char *DwcMatch_GetWork(void);
extern int Dwc_HasError(void);
extern void *GsBrowser_GetServer(void *a, int b);
extern int GsServer_GetIntField(void *self, const unsigned char *name, int fallback);

int func_02051ab0(int a0, const unsigned char *a1, int a2) {
    if (DwcMatch_GetWork() == 0 || Dwc_HasError() != 0) {
        return a2;
    }
    {
        char *h = DwcMatch_GetWork();
        void *r = GsBrowser_GetServer(*(void **)(h + 0xe4), a0);
        if (r != 0) {
            a2 = GsServer_GetIntField(r, a1, a2);
        }
    }
    return a2;
}
