/* func_0204d438: dispatch on func_020498f0()->f21 — 0 -> func_0204aaf4(a0),
 * else func_0204ab88(a0). legacy_sp3 tier (1.2/sp4). */
extern unsigned char *func_020498f0(void);
extern int func_0204aaf4(int);
extern int func_0204ab88(int);
int func_0204d438(int a0){
    if (func_020498f0()[21] == 0) return func_0204aaf4(a0);
    else return func_0204ab88(a0);
}
