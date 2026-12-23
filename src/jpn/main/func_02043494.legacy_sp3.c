#include <nitro/types.h>
extern int func_020aace8(const char *s);
extern char *func_020aad04(char *dst, const char *src);
extern int func_020aae4c(const u8 *a, const u8 *b);
extern int func_0209bb2c(void *a0);
extern int func_0209ba6c(void *a0);
extern long long func_0209bdac(void *date, void *time);
extern int func_020acd0c(const char *s);
extern char data_020feb48[];
extern const u8 *data_020feb18[];
extern int data_021aa380;
extern long long data_0219d988;
extern int data_0219d984;
int func_02043494(const char *s) {
    int date[4];
    int time[3];
    char buf[36];
    long long now, then;
    int i;
    if (!(func_020aace8(s) != func_020aace8(data_020feb48))) {
    if (!(s[7] != ' ')) {
    if (!(s[11] != ' ')) {
    if (!(s[16] != ' ')) {
    if (!(s[19] != ':')) {
    if (!(s[22] != ':')) {
    if (!(s[25] != ' ')) {
    if (!(func_0209bb2c(date) != 0)) {
    if (!(func_0209ba6c(time) != 0)) {
    now = func_0209bdac(date, time);
    if (!(now == -1)) {
    func_020aad04(buf, s);
    buf[7] = 0;
    buf[11] = 0;
    buf[16] = 0;
    buf[19] = 0;
    buf[22] = 0;
    buf[25] = 0;
    data_021aa380 = 0;
    date[0] = func_020acd0c(buf + 12);
    if (!(data_021aa380 == 34)) {
    date[0] -= 2000;
    date[1] = 13;
    for (i = 0; i < 12; i++) {
        if (func_020aae4c(data_020feb18[i], (const u8 *)(buf + 8)) == 0) {
            date[1] = i + 1;
            break;
        }
    }
    if (!((unsigned int)date[1] > 12)) {
    data_021aa380 = 0;
    date[2] = func_020acd0c(buf + 5);
    if (!(data_021aa380 == 34)) {
    data_021aa380 = 0;
    time[0] = func_020acd0c(buf + 17);
    if (!(data_021aa380 == 34)) {
    data_021aa380 = 0;
    time[1] = func_020acd0c(buf + 20);
    if (!(data_021aa380 == 34)) {
    data_021aa380 = 0;
    time[2] = func_020acd0c(buf + 23);
    if (!(data_021aa380 == 34)) {
    then = func_0209bdac(date, time);
    if (!(then == -1)) {
    data_0219d988 = now - then;
    data_0219d984 = 1;
    return 1;
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    return 0;
}


