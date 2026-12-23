/* func_02060c28: null-or-default. Calls func_02060c48(s, name); if it
 * returns null, returns data_021012f8 instead. sp3.
 */

extern char *func_02060c48(char *s, char *name);
extern char data_021012f8[];

char *func_02060c28(char *s, char *name) {
    char *r = func_02060c48(s, name);
    if (r == 0) return data_021012f8;
    return r;
}
