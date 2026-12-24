/* CPS_SetRootCa: chase global->f4->fa4->f12; if non-null, store a0/a1 at f814/f818.
 * Shares gOsThreadInfo with CPS_SocDatagramMode. Legacy 1.2/sp2p3 (predicated
 * stores). */
extern char gOsThreadInfo[];
void CPS_SetRootCa(int a0, int a1){
    char *q = *(char **)(*(char **)(gOsThreadInfo + 4) + 0xa4);
    char *r;
    if (!q) return;
    r = *(char **)(q + 12);
    if (r){
        *(int *)(r + 0x814) = a0;
        *(int *)(r + 0x818) = a1;
    }
}
