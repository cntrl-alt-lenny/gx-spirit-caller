extern void *DwcAp_GetWorkBlock(int sel);
extern int DwcNetCheck_StartCheck(void *);
extern void DwcAp_RecordError(int);

int func_0203ef68(void) {
    if (DwcNetCheck_StartCheck(DwcAp_GetWorkBlock(8)) == 0) {
        return 0xe;
    }
    DwcAp_RecordError(3);
    return 0x11;
}
