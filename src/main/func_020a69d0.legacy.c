/* func_020a69d0: append at the NUL — Strcpy(a0 + strlen(a0), a1); return a0.
 * Legacy 1.2/sp2p3. */
extern int Strlen(char *);
extern char *Strcpy(char *dst, const char *src);
char *func_020a69d0(char *a0, const char *a1){
    int len = Strlen(a0);
    Strcpy(a0 + len, a1);
    return a0;
}
