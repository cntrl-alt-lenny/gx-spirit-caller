/* DwcAp_RecordError: allocate via DwcAp_GetWorkBlock(1), stash a0 at +12 and a status
 * byte (DwcAp_GetState) at +10. legacy_sp3 tier (1.2/sp4). */
extern char *DwcAp_GetWorkBlock(int sel);
extern int DwcAp_GetState(void);
void DwcAp_RecordError(int a0){
    char *obj = DwcAp_GetWorkBlock(1);
    *(int *)(obj + 12) = a0;
    *(char *)(obj + 10) = (char)DwcAp_GetState();
}
