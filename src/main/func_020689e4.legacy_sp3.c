typedef struct {
    char _pad_18[0x18];
    void *field_18;
} Obj02068ab4;
extern int func_02068ab4(Obj02068ab4 *self, int b, int c);
extern double func_020ac45c(const char *str);

double func_020689e4(Obj02068ab4 *self, int b, double fallback)
{
    int result = func_02068ab4(self, b, 0);
    if (result != 0) {
        fallback = func_020ac45c((const char *)result);
    }
    return fallback;
}
