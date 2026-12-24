/* func_02053414: arg-shuffle forward — OS_SNPrintf(a2, 13, &table, a0, a1)
 * with a1 spilled as the 5th (stack) arg. legacy_sp3 tier (1.2/sp4). */
extern char data_020ff9f0[];
extern int OS_SNPrintf(char *, int, void *, ...);
void func_02053414(unsigned long long key, void *text){
    OS_SNPrintf(text, 13, data_020ff9f0, key);
}
