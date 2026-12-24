/* func_0204f9dc: f13-byte sibling of func_0204f9b0. legacy_sp3 tier (1.2/sp4). */
extern unsigned char *DwcMatch_GetWork(void);
int func_0204f9dc(void){
    if (!DwcMatch_GetWork()) return 0;
    return DwcMatch_GetWork()[13];
}
