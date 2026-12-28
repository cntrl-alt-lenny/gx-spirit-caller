extern void *DwcAp_GetWorkBlock(int sel);
struct DwcNetCheckConfig;
extern int DwcNetCheck_StartCheck(struct DwcNetCheckConfig *config);
extern void DwcAp_RecordError(int);

int DwcAp_StartNetworkCheck(void) {
    if (DwcNetCheck_StartCheck(DwcAp_GetWorkBlock(8)) == 0) {
        return 0xe;
    }
    DwcAp_RecordError(3);
    return 0x11;
}
