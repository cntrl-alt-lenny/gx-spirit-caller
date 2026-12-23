typedef char *va_list;
#define va_start(ap, last) ((ap) = (va_list)(((unsigned long)&(last) & ~3) + 4))

extern int func_020a96fc(unsigned char *dst, unsigned int limit, const char *fmt, char *ap);

int func_020a9764(unsigned char *dst, unsigned int limit, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    return func_020a96fc(dst, limit, fmt, ap);
}
