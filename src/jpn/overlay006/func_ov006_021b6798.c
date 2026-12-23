extern void Fill32(int value, void *dest, int size);
extern unsigned int func_0202b08c(int id);
extern int func_0202b95c(int id);
extern int func_0202bacc(int a);
extern int func_ov006_021b7140(void *self, int dst, int src, int id, int amount);
extern int func_ov006_021b7ab0(char *self, int b);
extern int func_ov006_021b7b94(void *self, int idx, int value);
extern int func_ov006_021b7bc0(void *self, int i, int j, int v);
extern int func_ov006_021b833c(void *self, int idx, int mode);
extern int func_ov006_021b8af4(void *self);
/* The original caller supplies self although this initializer ignores it. */
extern int func_ov006_021b8c30();
extern char data_ov006_0224f328[];
extern int data_020b4674;

typedef struct {
    unsigned short id;
    unsigned char amount;
    unsigned char pad;
} Entry;

int func_ov006_021b6798(char *self) {
    int i, j;
    int count, total, id, scan, limit;
    Entry *entry;

    Fill32(0, data_ov006_0224f328, 0xca98);
    func_ov006_021b8c30(self);
    func_ov006_021b8af4(self);
    for (i = 0; i < 5; i++) {
        func_ov006_021b833c(self, i, 0);
    }
    limit = data_020b4674;
    count = 0;
    total = 0;
    scan = 1;
    if (limit >= 1) {
        entry = (Entry *)(self + 0x62a0);
        do {
            id = func_0202b08c(scan);
            if ((unsigned int)(id - 0x1386) > 2 || func_0202bacc(id) != 0) {
                int kind = func_0202b95c(id);
                if (kind < 3) {
                    entry->id = id;
                    total += (entry->amount = 2);
                    entry++;
                    count++;
                }
            }
            scan++;
        } while (scan <= limit);
    }
    *(unsigned short *)(self + 0x8160) = count;
    *(unsigned short *)(self + 0x816a) = total;
    for (i = 0; i < count; i++) {
        Entry *src = &((Entry *)(self + 0x62a0))[i];
        int slot = func_0202b95c(src->id);
        func_ov006_021b7140(self, slot + 1, 0, src->id, 1);
    }
    for (i = 0; i < 5; i++) {
        func_ov006_021b7b94(self, i, 8);
        func_ov006_021b7bc0(self, i, 0, -1);
        func_ov006_021b7bc0(self, i, 1, -1);
        func_ov006_021b7bc0(self, i, 2, -1);
        func_ov006_021b7bc0(self, i, 3, -1);
        func_ov006_021b7bc0(self, i, 4, -1);
        func_ov006_021b7bc0(self, i, 5, -1);
        func_ov006_021b7bc0(self, i, 6, -1);
        func_ov006_021b7ab0(self, i);
    }
    for (j = 0; j < 5; j++) {
        ((unsigned short *)(self + 0x8174))[j] = ((unsigned short *)(self + 0x816a))[j];
    }
    return 1;
}
