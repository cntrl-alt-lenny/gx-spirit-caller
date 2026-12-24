/* func_0204d438: dispatch on DwcMatch_GetWork()->f21 — 0 -> func_0204aaf4(a0),
 * else func_0204ab88(a0). legacy_sp3 tier (1.2/sp4). */
extern unsigned char *DwcMatch_GetWork(void);
extern int func_0204aaf4(int);
extern int func_0204ab88(int);
int func_0204d438(int a0){
    if (DwcMatch_GetWork()[21] == 0) return func_0204aaf4(a0);
    else return func_0204ab88(a0);
}
