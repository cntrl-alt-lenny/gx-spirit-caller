/* GsData_GetReplyField: null-or-default. Calls GsData_FindReplyField(s, name); if it
 * returns null, returns data_021012f8 instead. sp3.
 */

extern char *GsData_FindReplyField(char *s, char *name);
extern char data_021012f8[];

char *GsData_GetReplyField(char *s, char *name) {
    char *r = GsData_FindReplyField(s, name);
    if (r == 0) return data_021012f8;
    return r;
}
