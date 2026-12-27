extern char data_0210271c[];
extern int printf(const char *fmt, ...);
extern void abort(void);

void Assert_Fail(const char *expr, const char *file, const char *func, int line) {
    printf(data_0210271c, expr, file, func, line);
    abort();
}
