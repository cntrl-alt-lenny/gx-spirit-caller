typedef struct { unsigned short id; unsigned char count; unsigned char pad; } Entry;
extern int data_020b4674;
extern unsigned int func_0202b08c(int id);
extern unsigned char func_0202b998(void);
extern int func_0202bacc(int a);
extern int func_ov006_021b833c(void *self, int idx, int mode);

int func_ov006_021b7bfc(void *self) {
    char *base = (char *)self;
    int j, count, amount, total, id, limit, i;
    Entry *entry;
    for (j = 0; j < 5; j++) {
        func_ov006_021b833c(self, j, 0);
    }
    limit = data_020b4674;
    count = 0;
    total = 0;
    i = 1;
    if (limit > 1) {
        entry = (Entry *)(base + 0x2a0);
        entry = (Entry *)((char *)entry + 0x6000);
        do {
            id = func_0202b08c(i);
            amount = func_0202b998();
            if (amount > 0 || func_0202bacc(id) != 0) {
                entry->id = id;
                entry->count = amount;
                total += amount;
                entry++;
                count++;
            }
            i++;
        } while (i < limit);
    }
    *(unsigned short *)(base + 0x8160) = count;
    *(unsigned short *)(base + 0x816a) = total;
    return 1;
}


