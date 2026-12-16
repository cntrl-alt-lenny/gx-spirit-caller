extern int func_ov006_021b9000(unsigned short *, unsigned short *);
extern int func_020059b0(void *, void *, int, int, int (*)(unsigned short *, unsigned short *));
extern char data_021040ac[];
typedef union {
    struct { unsigned short id; unsigned char count, pad; };
    unsigned int value;
} Entry;
typedef struct {
    char pad[0x6294];
    int allowMissing;
    int removeEmpty;
    int reserved;
    Entry collection[1520];
    Entry deck[128];
    Entry extra[128];
    Entry side[128];
    Entry temp[64];
    unsigned short counts[5];
    unsigned short totals[5];
} Inventory;
static inline int entryId(Entry *entries, int index) {
    return *(unsigned short *)((char *)entries + (index << 2));
}

int func_ov006_021b7240(Inventory *base, int dest, int src, int id, int amount) {
    Entry *p;
    int count, idx, i;
    Entry key;
    key.value = 0;
    key.id = id;
    switch (src) {
    case 0: p = base->collection; break;
    case 1: p = base->deck; break;
    case 2: p = base->extra; break;
    case 3: p = base->side; break;
    case 4: p = base->temp; break;
    default: goto addEntry;
    }
    {
        count = base->counts[src];
        idx = 0;
        if (count > 0) idx = func_020059b0(&key, p, (unsigned short)count, 4, func_ov006_021b9000);
        if (idx >= count) {
            if (!base->allowMissing) return 0;
        } else {
            Entry *e = &p[idx];
            if (!base->allowMissing && e->count - amount < 0) return 0;
            if (e->count - amount <= 0) {
                base->totals[src] -= e->count;
                if (src == 0 && !base->removeEmpty) e->count = 0;
                else {
                    for (i = idx + 1; i < count; i++) p[i-1].value = p[i].value;
                    base->counts[src] = count - 1;
                }
            } else {
                e->count -= amount;
                base->totals[src] -= amount;
            }
        }
    }
addEntry:
    switch (dest) {
    case 0: p = base->collection; break;
    case 1: p = base->deck; break;
    case 2: p = base->extra; break;
    case 3: p = base->side; break;
    case 4: p = base->temp; break;
    default: goto done;
    }
    count = base->counts[dest];
    idx = 0;
    if (count > 0) idx = func_020059b0(&key, p, (unsigned short)count, 4, func_ov006_021b9000);
    if (idx >= count) {
        if (count == 0) {
            p[0].id = id; p[0].count = amount;
            base->counts[dest] = 1;
        } else {
            idx = *(int *)(data_021040ac + 0x28);
            if (p[idx].id < id) {
                while (idx < count - 1 && entryId(p, idx + 1) < id) idx++;
                for (i = count - 1; i >= idx + 1; i--) p[i+1].value = p[i].value;
                idx++;
            } else {
                while (idx > 0 && entryId(p, idx - 1) > id) idx--;
                for (i = count - 1; i >= idx; i--) p[i+1].value = p[i].value;
            }
            p[idx].id = id; p[idx].count = amount;
            base->counts[dest] = count + 1;
        }
        base->totals[dest] += amount;
    } else {
        Entry *e = &p[idx];
        int old = e->count;
        if (old + amount >= 9) {
            base->totals[dest] += 9 - old;
            e->count = 9;
        } else {
            e->count = old + amount;
            base->totals[dest] += amount;
        }
    }
done:
    return 1;
}
