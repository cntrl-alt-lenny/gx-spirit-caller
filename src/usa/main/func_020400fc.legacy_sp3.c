typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    char tail[2];
} Record;
typedef struct {
    char *name;
    int fields[4];
    int flag;
    int tail;
} Settings;
extern Settings data_020fe47c;
extern char data_020fe56c[];
extern char *data_0219d8f4;
extern Record data_0219d8f8;
extern void *data_021a62f0[];
extern int func_020aae4c(const char *, const char *);
extern int func_02042018(void *, Settings *);
extern void func_020445c0(Record *rec);
extern int func_0203f770(void *, void *, void *);
extern int func_02041f80(void *arg0);
extern int func_0209172c(void *p);
extern void func_02041eb4(void *self, int a1);

int func_020400fc(int arg) {
    if (func_020aae4c(data_020fe47c.name, data_020fe56c) != 0) {
        data_020fe47c.flag = 1;
    }
    data_020fe47c.fields[2] = *(int *)(data_0219d8f4 + 0x120c);
    data_020fe47c.fields[3] = *(int *)(data_0219d8f4 + 0x1210);
    if (func_02042018(*(void **)(data_0219d8f4 + 0x1314), &data_020fe47c) != 0) return 4;
    if (arg == 1) func_020445c0(&data_0219d8f8);
    *(int *)(data_0219d8f4 + 0x1004) = func_0203f770(*(void **)(data_0219d8f4 + 0x1314), data_0219d8f4 + 0x1200, (void *)((unsigned int)data_0219d8f4 + 0x11cc));
    if (*(int *)(data_0219d8f4 + 0x1004) != 0) return 4;
    if (func_02041f80(*(void **)(data_0219d8f4 + 0x1314)) != 0) return 4;
    func_02041eb4(*(void **)(data_0219d8f4 + 0x1314), func_0209172c(data_021a62f0[1]) - 1);
    return 0;
}

