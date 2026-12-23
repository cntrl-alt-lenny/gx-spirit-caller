extern char *Strchr(char *s, int c);
extern void func_02045bd4(const char *key, const char *value, char *out, int sep);
extern int func_020aace8(const char *s);

int func_02045b8c(const char *key, const char *value, char *out, int sep) {
    func_02045bd4(key, value, Strchr(out, 0), sep);
    return func_020aace8(out);
}
