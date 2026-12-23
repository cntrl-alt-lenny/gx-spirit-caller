typedef struct {
    const char *cursor;
    int ungetFlag;
} CharSrc_t;
typedef int (*GetcFn)(void *, int, int);
extern int func_020aaab8(void *, int, int);
extern double func_020ab03c(int, GetcFn, CharSrc_t *, int *, int *);
extern double func_020aff68(double value);
extern int data_021aa380;

double func_020ac288(const char *str, char **endptr) {
    int consumed;
    int overflowFlag;
    CharSrc_t src;
    double value;
    double magnitude;
    src.cursor = str;
    src.ungetFlag = 0;
    value = func_020ab03c(0x7fffffff, func_020aaab8, &src, &consumed, &overflowFlag);
    if (endptr != 0) {
        *endptr = (char *)str + consumed;
    }
    magnitude = func_020aff68(value);
    if (overflowFlag != 0 || (0.0 != value && (magnitude < 2.2250738585072014e-308 || magnitude > 1.7976931348623157e308))) {
        data_021aa380 = 0x22;
    }
    return value;
}
