/* DwcMatch_ReleaseWork -> src/main/DwcMatch_ReleaseWork.legacy_sp3.c (mwcc 1.2/sp4: push{lr}+sub sp,#4+pop{pc}) */
extern void *gDwcMatchTimer;
extern unsigned char gDwcMatchOnce;   /* 2 bytes cleared at +0,+1 */
extern void *gDwcMatchExtraFilter;
extern void DwcMatch_SetWork(void *);
extern void Dwc_FreeMemory(int allocationKind, void *memory, int size);
extern void DwcMatch_ClearSearchKeys(void);

void DwcMatch_ReleaseWork(void) {
    DwcMatch_SetWork(0);
    if (gDwcMatchExtraFilter != 0) {
        Dwc_FreeMemory(4, /*r1 leftover*/ gDwcMatchExtraFilter, 0);
        gDwcMatchExtraFilter = 0;
    }
    DwcMatch_ClearSearchKeys();
    if (gDwcMatchTimer != 0) {
        Dwc_FreeMemory(4, gDwcMatchTimer, 0);
        gDwcMatchTimer = 0;
    }
    (&gDwcMatchOnce)[0] = 0;
    (&gDwcMatchOnce)[1] = 0;
}
