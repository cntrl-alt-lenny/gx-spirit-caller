extern int func_0201a4dc(void);
extern int func_0201a824(void);
extern void func_ov000_021b13b8(void *);
extern char data_ov013_021cbb20[], data_ov013_021cbb40[];
extern char data_ov013_021cbb60[], data_ov013_021cbb7c[];
extern char data_ov013_021cbb94[], data_ov013_021cbbb0[];
typedef struct {
    char pad[0x1a4];
    unsigned int unused : 18;
    unsigned int page : 3;
    unsigned int rest : 11;
} State;
typedef struct {
    char pad[0x17c];
    unsigned int flag : 1;
    unsigned int rest : 31;
} Context;
extern State data_ov013_021cbc00;
extern Context data_ov013_021cbc3c;
int func_ov013_021ca70c(void) {
    State *a = &data_ov013_021cbc00;
    Context *b = &data_ov013_021cbc3c;
    void *p = 0;
    switch (a->page) {
    case 0:
        switch (func_0201a4dc()) {
        case 1: p = data_ov013_021cbb20; break;
        case 2:
        case 3: p = data_ov013_021cbb40; break;
        }
        break;
    case 1:
        if (func_0201a824()) {
            if (b->flag) p = data_ov013_021cbb60;
            else p = data_ov013_021cbb7c;
        } else p = data_ov013_021cbb94;
        break;
    default: p = data_ov013_021cbbb0; break;
    }
    if (p) func_ov000_021b13b8(p);
    return p != 0;
}
