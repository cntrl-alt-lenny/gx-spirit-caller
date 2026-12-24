/* func_0204d3c4: dispatch on func_0204987c()->f21 — 0 -> func_0204aa80(a0),
 * else func_0204ab14(a0). legacy_sp3 tier (1.2/sp4). */
extern unsigned char *func_0204987c(void);
extern int func_0204aa80(int);
extern int func_0204ab14(int);
int func_0204d3c4(int a0){
    if (func_0204987c()[21] == 0) return func_0204aa80(a0);
    else return func_0204ab14(a0);
}
