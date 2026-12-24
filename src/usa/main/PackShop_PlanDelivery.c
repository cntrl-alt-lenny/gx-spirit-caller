typedef struct {
    char pad[0x38];
    void *seed;
} State_02009dec;

extern State_02009dec gSharedState;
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

extern Table_02009dec gSave;
extern void func_020a985c(void *p);
extern int func_020a9828(void);

void PackShop_PlanDelivery(void) {
    int i;
    int threshold;

    func_020a985c(gSharedState.seed);
    for (i = 0; i < 26; i++) {
        int kind = gSave.entries[i].kind;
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
        if (gSave.entries[i].value < threshold) {
            gSave.entries[i].increment = func_020a9828() % 21 + 20;
        }
    }
}
