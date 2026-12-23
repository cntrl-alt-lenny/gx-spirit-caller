extern char *func_02040d98(void *self, const char *key);
extern int func_020aace8(const char *s);
extern int func_020436d8(const char *s, int len, char *buf, unsigned size);

int func_02040d44(void *self, const char *key, char *buf, unsigned size) {
    char *s = func_02040d98(self, key);
    int n;
    if (s == 0) {
        return 0;
    }
    n = func_020436d8(s, func_020aace8(s), buf, size);
    if (n == -1 || (unsigned)n >= size) {
        return n;
    }
    buf[n] = 0;
    return n;
}
