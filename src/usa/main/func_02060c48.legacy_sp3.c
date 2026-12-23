typedef struct {
    char s[0x100];
} key_02060cbc_t;

extern key_02060cbc_t data_020bec78;
extern int data_0219e440;
extern char data_02101314[];
extern char data_0219e648[2][0x100];
extern void func_020aae1c(char *dst, char *src);
extern char *func_020aafd0(char *haystack, char *needle);
extern int func_020aace8(char *s);

char *func_02060c48(char *s, char *name) {
    key_02060cbc_t key = data_020bec78;
    char *p;
    char *d;
    char *ret;

    data_0219e440 ^= 1;
    func_020aae1c(key.s, name);
    func_020aae1c(key.s, data_02101314);
    p = func_020aafd0(s, key.s);
    if (p == 0) {
        return 0;
    }
    p += func_020aace8(key.s);
    ret = data_0219e648[data_0219e440];
    d = ret;
    while (*p != 0 && *p != '\\') {
        *d++ = *p++;
    }
    *d = 0;
    return ret;
}
