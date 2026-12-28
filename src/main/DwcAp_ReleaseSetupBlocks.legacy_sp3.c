extern void *gDwcApSearch;
extern void *gDwcApCallbacks;
extern void DwcAp_FreeWorkBlock(int block, void *p, int size);

void DwcAp_ReleaseSetupBlocks(void) {
    DwcAp_FreeWorkBlock(8, gDwcApCallbacks, 0xc);
    DwcAp_FreeWorkBlock(0x10, gDwcApSearch, 0xd18);
}
