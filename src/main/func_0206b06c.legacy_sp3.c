/* func_0206b06c -> route as func_0206b06c.legacy_sp3.c (mwcc 1.2/sp4).
 * Copy a NUL-terminated string and advance two cursors: if src is null use
 * the default string data_02101df8; n = strlen(src)+1; memcpy(*pdst, src, n);
 * *padv += n; *pdst += n. VERIFIED byte-exact under sp3, incl. the
 * movs r7,r1 / ldreq r7,=data idiom and the literal pool. */
extern char data_02101df8[];
extern int  func_020aaddc(char *s);                       /* strlen */
extern void func_020a7368(char *dst, char *src, int n);   /* memcpy */

void func_0206b06c(char **pdst, char *src, int *padv) {
    int n;
    if (src == 0) src = data_02101df8;
    n = func_020aaddc(src) + 1;
    func_020a7368(*pdst, src, n);
    *padv += n;
    *pdst += n;
}
