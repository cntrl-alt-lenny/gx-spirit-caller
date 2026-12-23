typedef char *va_list;
#define va_start(ap, last) ((ap) = (va_list)(((unsigned long)&(last) & ~3) + 4))

extern int vsnprintf(unsigned char *dst, unsigned int limit, const char *fmt, char *ap);

int snprintf(unsigned char *dst, unsigned int limit, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    return vsnprintf(dst, limit, fmt, ap);
}
