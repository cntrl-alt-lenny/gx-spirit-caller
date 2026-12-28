/* DwcMatch_CheckCommandResult: dispatch on DwcMatch_GetWork()->f21 — 0 -> DwcMatch_CheckBrowserResult(a0),
 * else DwcMatch_CheckGpResult(a0). legacy_sp3 tier (1.2/sp4). */
extern void *DwcMatch_GetWork(void);
extern int DwcMatch_CheckBrowserResult(int code);
extern int DwcMatch_CheckGpResult(int);
int DwcMatch_CheckCommandResult(int a0){
    if (((unsigned char *)DwcMatch_GetWork())[21] == 0) return DwcMatch_CheckBrowserResult(a0);
    else return DwcMatch_CheckGpResult(a0);
}
