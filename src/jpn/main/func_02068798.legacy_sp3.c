typedef struct { char _0[0x18]; int table; } rec_02068b54_t;
extern signed char *func_0206881c(signed char *s, int delim);
extern int func_02068888(char *str);
extern void GsServer_SetStringField(rec_02068b54_t *rec, void *name, void *value);
extern signed char data_02101c7c[];

void func_02068798(rec_02068b54_t *rec, signed char *s) {
    signed char *name;
    signed char *value;
    name = func_0206881c(s + 1, 0x5c);
    if (name == 0) return;
    do {
        value = func_0206881c(0, 0x5c);
        if (value == 0) value = data_02101c7c;
        if (func_02068888((char *)name) != 0) {
            GsServer_SetStringField(rec, name, value);
        }
        name = func_0206881c(0, 0x5c);
    } while (name != 0);
}
