typedef unsigned short u16;
typedef unsigned char u8;
typedef union { struct { u16 id; u8 count, pad; }; unsigned int value; } Entry;
extern int func_ov006_021b7240(void *, int, int, int, int);
extern int func_ov006_021b81dc(void *, int);
extern int func_ov006_021b8544(char *base, int group);
extern int func_ov006_021b8fa8(void *unused, int index);
extern int func_ov006_021b9a00(int index, int id);
extern int func_ov006_021b9010(unsigned short *a, unsigned short *b);
extern int func_020059b0(void *, void *, int, int, int (*)(unsigned short *, unsigned short *));
extern struct { char pad[0x28]; int index; } data_021040ac;
int func_ov006_021b75f0(char *self, int dst, int src, int id, int amount) {
    Entry *list;
    int j, pos, v, i;

    unsigned short *src_count;
    unsigned short *dst_count;
    Entry key;
    if (!func_ov006_021b7240(self, dst, src, id, amount)) return 0;
    src_count = (unsigned short *)(self + src * 2 + 0xc662);
    dst_count = (unsigned short *)(self + dst * 2 + 0xc662);
    for (i = 0; i < 5; i++) {
        if (i == dst || i == src) {
            func_ov006_021b81dc(self, i);
            key.value = 0;
            key.id = id;
            if (func_ov006_021b9a00(i, id)) {
                if (i == src) {
                    int n;
                    switch (src) {
                    case 0: list = (Entry *)(self + 0x9998); break;
                    case 1: list = (Entry *)(self + 0xb358); break;
                    case 2: list = (Entry *)(self + 0xb958); break;
                    case 3: list = (Entry *)(self + 0xbf58); break;
                    case 4: list = (Entry *)(self + 0xc458); break;
                    }
                    n = *src_count;
                    func_ov006_021b8fa8(self, src);
                    pos = 0;
                    if (n > 0) pos = func_020059b0(&key, list, (unsigned short)n, 4, func_ov006_021b9010);
                    if (pos < n) {
                        v = list[pos].count - amount;
                        if (v <= 0) {
                            if (src == 0 && *(int *)(self + 0x6298) == 0) list[pos].count = 0;
                            else {
                                for (j = pos + 1; j < n; j++) list[j - 1].value = list[j].value;
                                *src_count = n - 1;
                            }
                        } else list[pos].count = v;
                    }
                } else if (i == dst) {
                    int n;
                    switch (dst) {
                    case 0: list = (Entry *)(self + 0x9998); break;
                    case 1: list = (Entry *)(self + 0xb358); break;
                    case 2: list = (Entry *)(self + 0xb958); break;
                    case 3: list = (Entry *)(self + 0xbf58); break;
                    case 4: list = (Entry *)(self + 0xc458); break;
                    }
                    n = *dst_count;
                    func_ov006_021b8fa8(self, dst);
                    pos = 0;
                    if (n > 0) pos = func_020059b0(&key, list, (unsigned short)n, 4, func_ov006_021b9010);
                    if (pos >= n) {
                        if (n == 0) { list[0].id = id; list[0].count = amount; *dst_count = 1; }
                        else {
                            pos = data_021040ac.index;
                            if (func_ov006_021b9010(&list[pos].id, &key.id) < 0) {
                                while (pos < n - 1 && func_ov006_021b9010(&list[pos + 1].id, &key.id) < 0) pos++;
                                for (j = n - 1; j >= pos + 1; j--) list[j + 1].value = list[j].value;
                                pos++;
                            } else {
                                while (pos > 0 && func_ov006_021b9010(&list[pos - 1].id, &key.id) > 0) pos--;
                                for (j = n - 1; j >= pos; j--) list[j + 1].value = list[j].value;
                            }
                            list[pos].id = id; list[pos].count = amount; *dst_count = n + 1;
                        }
                    } else {
                        v = list[pos].count;
                        v += amount;
                        if (v >= 9) list[pos].count = 9; else list[pos].count = v;
                    }
                }
                func_ov006_021b8544(self, i);
            }
        }
    }
    return 1;
}
