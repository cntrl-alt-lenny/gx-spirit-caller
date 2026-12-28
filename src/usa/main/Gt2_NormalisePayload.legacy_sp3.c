extern char gGt2EmptyString[];
extern int func_020aace8(const char *s);

void Gt2_NormalisePayload(char **str, int *len) {
    if (*str == 0) {
        *str = gGt2EmptyString;
        *len = 0;
        return;
    }
    if (*len == -1) {
        *len = func_020aace8(*str) + 1;
    }
}
