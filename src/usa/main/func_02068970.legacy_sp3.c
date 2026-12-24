typedef struct {
    char _pad_18[0x18];
    void *field_18;
} Obj02068ab4;
extern int func_02068a40(Obj02068ab4 *self, int b, int c);
extern double func_020ac368(const char *str);

double func_02068970(Obj02068ab4 *self, int b, double fallback)
{
    int result = func_02068a40(self, b, 0);
    if (result != 0) {
        fallback = func_020ac368((const char *)result);
    }
    return fallback;
}
