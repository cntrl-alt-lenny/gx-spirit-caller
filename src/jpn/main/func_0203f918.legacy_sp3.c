typedef struct { const char *key; char *value; } KeyValue;
typedef struct { char pad[0x1a34]; KeyValue entries[0x20]; } Table;
extern char *data_0219d8f4;
extern int data_0219d8f0, data_021aa380;
extern char data_020fe4fc[], data_020fe504[], data_020fe510[], data_020fe51c[];
extern char data_020fe524[], data_020fe52c[], data_020fe538[], data_020fe544[];
extern char *func_02040d98(Table *table, const char *key);
extern int func_02043494(const char *s);
extern int func_020acd0c(const char *s);
extern int func_02040d44(void *self, const char *key, char *buf, unsigned size);
extern int func_02040d04(int arg0, int arg1, int arg2, int arg3);
extern int func_020acc44(const char *str, char **endptr, int base);
extern int func_020aace8(const char *s);

int func_0203f918(void) {
    char *end = 0;
    int status;
    int value;
    end = func_02040d98(*(Table **)(data_0219d8f4 + 0x1314), data_020fe4fc);
    if (end != 0) func_02043494(end);
    end = 0;
    data_021aa380 = 0;
    status = func_020acd0c(func_02040d98(*(Table **)(data_0219d8f4 + 0x1314), data_020fe504));
    if (data_021aa380 == 0x22) {
        *(int *)(data_0219d8f4 + 0x1008) = 0x4e85;
        return 12;
    }
    if (status != 200) {
        *(int *)(data_0219d8f4 + 0x1008) = status + 0x59d8;
        return 18;
    }
    if (func_02040d44(*(void **)(data_0219d8f4 + 0x1314), data_020fe510, data_0219d8f4 + 0x100c, 4) <= 0) {
        *(int *)(data_0219d8f4 + 0x1008) = 0x4e85;
        return 14;
    }
    value = func_020acc44(data_0219d8f4 + 0x100c, &end, 10);
    if (end != data_0219d8f4 + 0x100c + func_020aace8(data_0219d8f4 + 0x100c)) {
        *(int *)(data_0219d8f4 + 0x1008) = 0x4e85;
        return 12;
    }
    *(int *)(data_0219d8f4 + 0x1008) = value + 0x4e20;
    if (value < 100) {
        data_0219d8f4[0x1052] = 0;
        data_0219d8f4[0x101f] = 0;
        data_0219d8f4[0x117f] = 0;
        data_0219d8f4[0x1010] = 0;
        data_0219d8f4[0x1188] = 0;
        func_02040d44(*(void **)(data_0219d8f4 + 0x1314), data_020fe51c, data_0219d8f4 + 0x1052, 0x12d);
        func_02040d44(*(void **)(data_0219d8f4 + 0x1314), data_020fe524, data_0219d8f4 + 0x101f, 0x33);
        func_02040d44(*(void **)(data_0219d8f4 + 0x1314), data_020fe52c, data_0219d8f4 + 0x117f, 9);
        func_02040d44(*(void **)(data_0219d8f4 + 0x1314), data_020fe538, data_0219d8f4 + 0x1010, 15);
        func_02040d04((int)*(void **)(data_0219d8f4 + 0x1314), (int)data_020fe544, (int)(data_0219d8f4 + 0x1188), 0x41);
        data_0219d8f4[0x11b3] = 0;
        if (value != 40) data_0219d8f0 = 1;
        else data_0219d8f0 = 2;
    }
    return 0;
}

