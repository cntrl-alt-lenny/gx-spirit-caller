extern void *gDwcApSearch;
extern void *gDwcAp_WorkBlock2;
extern void *gDwcApSocketSettings;
extern void *gDwcApCallbacks;
extern void *gDwcApContext;

void *DwcAp_GetWorkBlock(int sel) {
    if (sel & 0x1) {
        return gDwcApContext;
    }
    if (sel & 0x2) {
        return gDwcAp_WorkBlock2;
    }
    if (sel & 0x4) {
        return gDwcApSocketSettings;
    }
    if (sel & 0x8) {
        return gDwcApCallbacks;
    }
    if (sel & 0x10) {
        return gDwcApSearch;
    }
    return 0;
}
