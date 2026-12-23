extern char data_02101474[];
extern int func_020aace8(const char *s);

void func_02064d3c(char **str, int *len) {
    if (*str == 0) {
        *str = data_02101474;
        *len = 0;
        return;
    }
    if (*len == -1) {
        *len = func_020aace8(*str) + 1;
    }
}
