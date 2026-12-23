/* func_0206aff8 -> route as func_0206aff8.legacy_sp3.c (mwcc 1.2/sp4).
 * Copy a NUL-terminated string and advance two cursors: if src is null use
 * the default string data_02101d18; n = strlen(src)+1; memcpy(*pdst, src, n);
 * *padv += n; *pdst += n. VERIFIED byte-exact under sp3, incl. the
 * movs r7,r1 / ldreq r7,=data idiom and the literal pool. */
extern char data_02101d18[];
extern int  func_020aace8(char *s);                       /* strlen */
extern void func_020a7274(char *dst, char *src, int n);   /* memcpy */

void func_0206aff8(char **pdst, char *src, int *padv) {
    int n;
    if (src == 0) src = data_02101d18;
    n = func_020aace8(src) + 1;
    func_020a7274(*pdst, src, n);
    *padv += n;
    *pdst += n;
}
