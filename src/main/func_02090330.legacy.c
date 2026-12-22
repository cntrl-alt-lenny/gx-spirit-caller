typedef struct {
    unsigned short value;
    unsigned short pad[2];
} Column;
extern const Column data_020c3198[];
extern const Column data_020c319a[];
extern const Column data_020c319c[];
extern int data_021a6348;
extern int data_021a633c;
extern int data_021a634c;
extern int data_021a6350;
extern int func_0208cee8(void);

void func_02090330(void) {
    int index = func_0208cee8();
    int a = data_020c3198[index].value;
    int b = data_020c319a[index].value;
    int c = data_020c319c[index].value;
    data_021a6348 = index;
    data_021a633c = a << 12;
    data_021a634c = b << 12;
    data_021a6350 = c << 12;
}
