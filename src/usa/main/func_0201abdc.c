/* func_0201abdc: linear search returning index or 0.
 *   r4 = n; GetSystemWork() (discarded);
 *   if (n >= 8) return 0;
 *   for (i = n; i < 8; i++) if (func_0201abbc(i)) return i;
 *   return 0;
 */

extern char *GetSystemWork(void);
extern int func_0201abbc(int i);

int func_0201abdc(int n) {
    int i;
    GetSystemWork();
    if (n >= 8) {
        return 0;
    }
    for (i = n; i < 8; i++) {
        if (func_0201abbc(i) != 0) {
            return i;
        }
    }
    return 0;
}
