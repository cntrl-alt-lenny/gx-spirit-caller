/* func_ov020_021aa59c: build the file path for archive entry idx into the
 * caller's string buffer — set the base path (entry idx of the path table),
 * append the suffix table, and write the language byte for the current
 * 3-bit region selector.
 *
 *     ldr r2,=adfbc; ldr r1,[r2,r1,lsl#2]; bl func_020a6a08   ; (a0, path[idx])
 *     ldr r1,=adf5c; mov r0,r4; bl func_020a6934              ; p = (a0, suffix)
 *     ldr r1,=02104e6c; ldr r2,=adce0; ldr r1,[r1,#4]; lsl#1d; lsr#1d
 *     ldrsb r1,[r2,r1]; strb r1,[r0,#0]                       ; *p = lang[region]
 */

extern const char *data_ov020_021adedc[];
extern char data_ov020_021adf5c[];
extern char data_ov020_021adce0[];
extern char *func_020a6a08(char *dst, const char *src);
extern char *func_020a6934(char *s, const char *part);

typedef struct { char gap0[4]; unsigned int region : 3; } RegionSel;
extern RegionSel data_02104e6c;

void func_ov020_021aa59c(char *a0, int idx) {
    char *p;
    func_020a6a08(a0, data_ov020_021adedc[idx]);
    p = func_020a6934(a0, data_ov020_021adf5c);
    *p = data_ov020_021adce0[data_02104e6c.region];
}
