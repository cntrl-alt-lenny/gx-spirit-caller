/* func_0204fa50: f13-byte sibling of func_0204fa24. legacy_sp3 tier (1.2/sp4). */
extern unsigned char *DwcMatch_GetWork(void);
int func_0204fa50(void){
    if (!DwcMatch_GetWork()) return 0;
    return DwcMatch_GetWork()[13];
}
