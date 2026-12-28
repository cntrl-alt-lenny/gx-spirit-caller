/* Runtime_CompareIgnoringCase: minimal pass-through thunk to stricmp. */

extern int stricmp(const unsigned char *s1, const unsigned char *s2);

int Runtime_CompareIgnoringCase(const char *a, const char *b) {
    return stricmp((const unsigned char *)a, (const unsigned char *)b);
}
