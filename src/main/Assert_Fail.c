extern char data_021027fc[];
extern int printf(const char *fmt, ...);
extern void abort(void);

void Assert_Fail(const char *expr, const char *file, const char *func, int line) {
    printf(data_021027fc, expr, file, func, line);
    abort();
}
