extern char gAssertFailureFormat[];
extern int printf(const char *fmt, ...);
extern void abort(void);

void Assert_Fail(const char *expr, const char *file, const char *func, int line) {
    printf(gAssertFailureFormat, expr, file, func, line);
    abort();
}
