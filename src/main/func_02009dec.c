typedef struct {
    char pad[0x38];
    void *seed;
} State_02009dec;

extern State_02009dec data_021040ac;
typedef struct {
    unsigned char kind;
    unsigned char value;
    unsigned char increment;
    char pad[0x19];
} Entry_02009dec;

typedef struct {
    char pad[0x156c];
    Entry_02009dec entries[26];
} Table_02009dec;

extern Table_02009dec data_02104f4c;
extern void func_020a9950(void *p);
extern int func_020a991c(void);

void func_02009dec(void) {
    int i;
    int threshold;

    func_020a9950(data_021040ac.seed);
    for (i = 0; i < 26; i++) {
        int kind = data_02104f4c.entries[i].kind;
        if (kind == 0) {
            continue;
        }
        switch (kind) {
        default:
            threshold = 15;
            break;
        case 2:
            threshold = 20;
            break;
        case 3:
        case 4:
            threshold = 25;
            break;
        }
        if (data_02104f4c.entries[i].value < threshold) {
            data_02104f4c.entries[i].increment = func_020a991c() % 21 + 20;
        }
    }
}
