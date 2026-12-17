extern void Fill32(int value, void *dest, int size);
extern unsigned int func_0202b0e0(int id);
/* No parameter list: the original passes the id without narrowing it to 16 bits. */
extern unsigned short func_0202b9b0();
extern int func_0202bb20(int a);
extern int func_ov006_021b7240(void *self, int dst, int src, int id, int amount);
extern int func_ov006_021b7bb0(char *self, int b);
extern int func_ov006_021b7c94(void *self, int idx, int value);
extern int func_ov006_021b7cc0(void *self, int i, int j, int v);
extern int func_ov006_021b843c(void *self, int idx, int mode);
extern int func_ov006_021b8bf4(void *self);
/* The original caller supplies self although this initializer ignores it. */
extern int func_ov006_021b8d30();
extern char data_ov006_0224f448[];
extern int data_020b4768;

typedef struct {
    unsigned short id;
    unsigned char amount;
    unsigned char pad;
} Entry;

int func_ov006_021b6898(char *self) {
    int i, j;
    int count, total, id, scan, limit;
    Entry *entry;

    Fill32(0, data_ov006_0224f448, 0xca98);
    func_ov006_021b8d30(self);
    func_ov006_021b8bf4(self);
    for (i = 0; i < 5; i++) {
        func_ov006_021b843c(self, i, 0);
    }
    limit = data_020b4768;
    count = 0;
    total = 0;
    scan = 1;
    if (limit >= 1) {
        entry = (Entry *)(self + 0x2a0);
        entry = (Entry *)((char *)entry + 0x6000);
        do {
            id = func_0202b0e0(scan);
            if ((unsigned int)(id - 0x1386) > 2 || func_0202bb20(id) != 0) {
                int kind = func_0202b9b0(id);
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
        unsigned short slot = func_0202b9b0(src->id);
        func_ov006_021b7240(self, slot + 1, 0, src->id, 1);
    }
    for (i = 0; i < 5; i++) {
        func_ov006_021b7c94(self, i, 8);
        func_ov006_021b7cc0(self, i, 0, -1);
        func_ov006_021b7cc0(self, i, 1, -1);
        func_ov006_021b7cc0(self, i, 2, -1);
        func_ov006_021b7cc0(self, i, 3, -1);
        func_ov006_021b7cc0(self, i, 4, -1);
        func_ov006_021b7cc0(self, i, 5, -1);
        func_ov006_021b7cc0(self, i, 6, -1);
        func_ov006_021b7bb0(self, i);
    }
    for (j = 0; j < 5; j++) {
        ((unsigned short *)(self + 0x8174))[j] = ((unsigned short *)(self + 0x816a))[j];
    }
    return 1;
}
