/* func_0204fa24: if DwcMatch_GetWork() is null return 0, else return its f14 byte
 * (re-calls the accessor). legacy_sp3 tier (1.2/sp4). */
extern unsigned char *DwcMatch_GetWork(void);
int func_0204fa24(void){
    if (!DwcMatch_GetWork()) return 0;
    return DwcMatch_GetWork()[14];
}
