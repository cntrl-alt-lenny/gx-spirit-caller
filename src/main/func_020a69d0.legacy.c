/* func_020a69d0: append at the NUL — func_020a6afc(a0 + strlen(a0), a1); return a0.
 * Legacy 1.2/sp2p3. */
extern int Strlen(char *);
extern char *func_020a6afc(char *dst, const char *src);
char *func_020a69d0(char *a0, const char *a1){
    int len = Strlen(a0);
    func_020a6afc(a0 + len, a1);
    return a0;
}
