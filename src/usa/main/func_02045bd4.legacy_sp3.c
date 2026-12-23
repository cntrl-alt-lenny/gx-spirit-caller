/* func_02045bd4: write one key and its value to out, each preceded by the
 * separator character. */
extern char data_020ff81c[];
extern int func_020aace8(const char *s);
extern int OS_SNPrintf(char *, int, const char *, ...);

void func_02045bd4(const char *key, const char *value, char *out, int sep) {
    OS_SNPrintf(out, 0x1000, data_020ff81c, sep, key, sep, value);
    func_020aace8(out);
}
