/* Ov020_MakeQuizPath: build the file path for archive entry idx into the
 * caller's string buffer — set the base path (entry idx of the path table),
 * append the suffix table, and write the language byte for the current
 * 3-bit region selector.
 *
 *     ldr r2,=adfbc; ldr r1,[r2,r1,lsl#2]; bl func_020a6afc   ; (a0, path[idx])
 *     ldr r1,=ae03c; mov r0,r4; bl func_020a6a28              ; p = (a0, suffix)
 *     ldr r1,=02104f4c; ldr r2,=addc0; ldr r1,[r1,#4]; lsl#1d; lsr#1d
 *     ldrsb r1,[r2,r1]; strb r1,[r0,#0]                       ; *p = lang[region]
 */

extern const char *gOv020_QuizFiles[];
extern char gOv020_LanguageMark[];
extern char gOv020_LanguageLetters[];
extern char *func_020a6afc(char *dst, const char *src);
extern char *func_020a6a28(char *s, const char *part);

typedef struct { char gap0[4]; unsigned int region : 3; } RegionSel;
extern RegionSel data_02104f4c;

void Ov020_MakeQuizPath(char *a0, int idx) {
    char *p;
    func_020a6afc(a0, gOv020_QuizFiles[idx]);
    p = func_020a6a28(a0, gOv020_LanguageMark);
    *p = gOv020_LanguageLetters[data_02104f4c.region];
}
