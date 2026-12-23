typedef struct {
    unsigned char type;
    char          _1[0x3];
    int           arg;
} item_0203a780_t;

typedef struct {
    unsigned int    count;
    item_0203a780_t items[1];
} list_0203a780_t;

extern void *NNS_SndArcGetGroupInfo(int idx);
extern int func_0203a644(int a0, int a1, int a2);
extern int func_0203a698(int a0, int a1, int a2);
extern int func_0203a6f4(int a0, int a1, int a2);

int func_0203a730(int a, int idx, int b) {
    list_0203a780_t *l = NNS_SndArcGetGroupInfo(idx);
    item_0203a780_t *it;
    unsigned int i;

    if (l == 0) {
        return 0;
    }
    for (i = 0; i < l->count; i++) {
        it = &l->items[i];
        switch (it->type) {
        case 0:
            if (func_0203a698(a, it->arg, b) == 0) {
                return 0;
            }
            break;
        case 3:
            if (func_0203a6f4(a, it->arg, b) == 0) {
                return 0;
            }
            break;
        case 1:
            if (func_0203a644(a, it->arg, b) == 0) {
                return 0;
            }
            break;
        case 2:
            break;
        }
    }
    return 1;
}
