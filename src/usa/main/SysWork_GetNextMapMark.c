/* SysWork_GetNextMapMark: linear search returning index or 0.
 *   r4 = n; GetSystemWork() (discarded);
 *   if (n >= 8) return 0;
 *   for (i = n; i < 8; i++) if (SysWork_HasMapMark(i)) return i;
 *   return 0;
 */

extern char *GetSystemWork(void);
extern int SysWork_HasMapMark(int i);

int SysWork_GetNextMapMark(int n) {
    int i;
    GetSystemWork();
    if (n >= 8) {
        return 0;
    }
    for (i = n; i < 8; i++) {
        if (SysWork_HasMapMark(i) != 0) {
            return i;
        }
    }
    return 0;
}
