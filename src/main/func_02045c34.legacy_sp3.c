extern char *Strchr(char *s, int c);
extern void func_02045c7c(const char *key, const char *value, char *out, int sep);
extern int func_020aaddc(const char *s);

int func_02045c34(const char *key, const char *value, char *out, int sep) {
    func_02045c7c(key, value, Strchr(out, 0), sep);
    return func_020aaddc(out);
}
