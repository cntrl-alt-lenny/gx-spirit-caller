typedef char *va_list;
#define va_start(ap, parm) ((ap) = (va_list)(((unsigned int)&(parm) & ~3) + 4))

extern int vsnprintf(unsigned char *dst, unsigned int limit, const char *fmt, char *ap);

/* sprintf: format into dst with no length limit. */
int sprintf(char *dst, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    return vsnprintf((unsigned char *)dst, 0xffffffff, fmt, ap);
}
