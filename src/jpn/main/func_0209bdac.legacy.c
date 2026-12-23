extern int func_0209be24(void *time);
extern int func_0209be40(void *date);

long long func_0209bdac(void *date, void *time) {
    int days = func_0209be40(date);
    int secs;
    if (days == -1) {
        return -1;
    }
    secs = func_0209be24(time);
    if (secs == -1) {
        return -1;
    }
    return (long long)days * 86400 + secs;
}
