/* func_0203f030: allocate two handles, feed them plus the caller's
 * object into func_0203edd4's table lookup/fanout, poke a global
 * constant, then validate the second handle -- returning a status
 * code that depends on validation success. */

extern void *DwcAp_GetWorkBlock(int sel);
extern void func_0203edd4(void *a0, void *a1, void *a2);
extern int SOC_Startup(void *a0);
extern void DwcAp_RecordError(int a0);

extern int data_0219ecdc;

int func_0203f030(void *a0) {
    void *h1 = DwcAp_GetWorkBlock(1);
    void *h4 = DwcAp_GetWorkBlock(4);

    func_0203edd4(h1, a0, h4);
    data_0219ecdc = 4;

    if (SOC_Startup(h4) == 0) {
        return 0xc;
    }

    DwcAp_RecordError(2);
    return 0x11;
}
