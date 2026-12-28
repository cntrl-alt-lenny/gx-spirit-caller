/* GsData_GetReplyField: null-or-default. Calls GsData_FindReplyField(s, name); if it
 * returns null, returns gGsData_EmptyString instead. sp3.
 */

extern char *GsData_FindReplyField(char *s, char *name);
extern char gGsData_EmptyString[];

char *GsData_GetReplyField(char *s, char *name) {
    char *r = GsData_FindReplyField(s, name);
    if (r == 0) return gGsData_EmptyString;
    return r;
}
