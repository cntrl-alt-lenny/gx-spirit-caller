typedef char *va_list;
#define va_start(ap, parm) ((ap) = (va_list)(((unsigned int)&(parm) & ~3) + 4))

extern int func_020a96fc(unsigned char *dst, unsigned int limit, const char *fmt, char *ap);

/* sprintf: format into dst with no length limit. */
int func_020a978c(char *dst, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    return func_020a96fc((unsigned char *)dst, 0xffffffff, fmt, ap);
}
