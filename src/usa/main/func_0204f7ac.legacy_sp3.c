typedef struct {
    unsigned char _pad00[0xd];
    unsigned char field_d;
    unsigned char _pad0e[0x15 - 0xe];
    unsigned char field_15;
    unsigned char field_16;
} State;

extern void *func_0204987c(void);
extern int OS_SNPrintf(char *, int, const char *, ...);
extern void func_02045bd4(const char *key, const char *value, char *out, int sep);
extern int func_02045b8c(const char *key, const char *value, char *out, int sep);
extern int func_02048fc4(int id, char *a, char *b);

extern char data_020ff888[]; /* "%u" */
extern char data_020ff978[]; /* "SCM" */
extern char data_020ff97c[]; /* "SCN" */
extern char data_020ff8e8[]; /* "VER" */

int func_0204f7ac(void) {
    char num[12];
    char text[32];

    if (((State *)func_0204987c())->field_15 != 2) {
        return 0;
    }
    OS_SNPrintf(num, 12, data_020ff888, ((State *)func_0204987c())->field_16 + 1);
    func_02045bd4(data_020ff978, num, text, '/');
    OS_SNPrintf(num, 12, data_020ff888, ((State *)func_0204987c())->field_d + 1);
    func_02045b8c(data_020ff97c, num, text, '/');
    OS_SNPrintf(num, 12, data_020ff888, 3);
    func_02045b8c(data_020ff8e8, num, text, '/');
    return func_02048fc4(6, text, 0);
}
