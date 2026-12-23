/* func_02045c7c: write one key and its value to out, each preceded by the
 * separator character. */
extern char data_020ff8fc[];
extern int func_020aaddc(const char *s);
extern int OS_SNPrintf(char *, int, const char *, ...);

void func_02045c7c(const char *key, const char *value, char *out, int sep) {
    OS_SNPrintf(out, 0x1000, data_020ff8fc, sep, key, sep, value);
    func_020aaddc(out);
}
