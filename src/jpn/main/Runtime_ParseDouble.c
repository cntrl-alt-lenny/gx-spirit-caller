typedef struct {
    const char *cursor;
    int ungetFlag;
} CharSrc_t;
typedef int (*GetcFn)(void *, int, int);
extern int __StringRead(void *, int, int);
extern double __strtold(int max, GetcFn read, CharSrc_t *ctx, int *consumed, int *overflow);
extern double Runtime_AbsoluteDouble(double value);
extern int gErrno;

double Runtime_ParseDouble(const char *str, char **endptr) {
    int consumed;
    int overflowFlag;
    CharSrc_t src;
    double value;
    double magnitude;
    src.cursor = str;
    src.ungetFlag = 0;
    value = __strtold(0x7fffffff, __StringRead, &src, &consumed, &overflowFlag);
    if (endptr != 0) {
        *endptr = (char *)str + consumed;
    }
    magnitude = Runtime_AbsoluteDouble(value);
    if (overflowFlag != 0 || (0.0 != value && (magnitude < 2.2250738585072014e-308 || magnitude > 1.7976931348623157e308))) {
        gErrno = 0x22;
    }
    return value;
}
