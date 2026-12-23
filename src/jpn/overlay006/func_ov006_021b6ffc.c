extern unsigned int func_02009730(void);
extern int func_0202b95c(int id);
extern int func_ov006_021b6f10(char *base, int kind, int target, int *out);
typedef struct {
    unsigned short id;
    unsigned char count;
    unsigned char pad;
} Entry;

typedef struct {
    char pad[0x7a60];
    Entry lists[3][128];
    char gap[0x100];
    unsigned short counts[5];
} Deck;

int func_ov006_021b6ffc(char *base) {
    Deck *deck = (Deck *)base;
    Entry *list;
    Entry *entry;
    int kind;
    int count;
    int i;
    int a, b, total, limit;
    unsigned int mode = func_02009730();
    int used = 0;
    for (kind = 0; kind < 5; kind++) {
        if (kind == 0 || kind == 4) continue;
        switch (kind) {
        case 1: list = deck->lists[0]; break;
        case 2: list = deck->lists[1]; break;
        case 3: list = deck->lists[2]; break;
        }
        count = deck->counts[kind];
        for (i = 0; i < count; i++) {
            entry = &list[i];
            a = func_ov006_021b6f10(base, 3, entry->id, 0);
            b = func_ov006_021b6f10(base, 1, entry->id, 0);
            total = a + (b + func_ov006_021b6f10(base, 2, entry->id, 0));
            limit = func_0202b95c(entry->id);
            if (total > limit) {
                if (total == 1 && limit == 0 && mode != 0 && used == 0) {
                    used = 1;
                } else {
                    return entry->id;
                }
            }
        }
    }
    return 0;
}
