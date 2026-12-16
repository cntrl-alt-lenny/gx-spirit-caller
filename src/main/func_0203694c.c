typedef struct { unsigned char pad[10]; unsigned char kind; unsigned char tail; } Info;
typedef struct { char pad34[0x34]; unsigned int id; char pad68[0x30]; unsigned short flags; signed char active; char pad6b[2]; signed char slot, priority, age; char pad70[4]; unsigned short arg; char tail[2]; } Entry;
extern unsigned char data_0219b2e0[];
extern Entry data_0219b760[];
extern void *func_02088d7c(void);
int func_0203694c(unsigned int id, int arg, int slot, unsigned int limit, int special) {
    Entry *p, *best;
    int start;
    unsigned int count;
    int same;
    int result;
    int i, end, kind;
    kind = (*(Info **)(data_0219b2e0 + 0x34))[(unsigned short)id].kind & 31;
    if (((id >> 20) & 15) != 4) {
        if (!special) { i = 0; end = 4; }
        else { i = 4; end = 20; }
    } else {
        if (slot >= 0) slot &= 7;
        i = 20; end = 28;
        if (func_02088d7c()) end--;
    }
    p = &data_0219b760[i];
    best = 0;
    start = i;
    count = 0;
    same = 0;
    result = -1;
    if (slot >= 0) {
        if (limit == 1) return i + slot;
        for (; i < end; i++, p++) {
            if (p->active >= 0) {
                unsigned int other = p->id;
                Info *info = &(*(Info **)(data_0219b2e0 + 0x34))[(unsigned short)other];
                if (p->slot != slot) continue;
                if (p->flags & 0x3003) continue;
                count++;
                if (kind) same = kind == (info->kind & 31);
                if (!same && other != id && p->arg != arg) continue;
                if (!best || p->priority < best->priority) best = p;
            } else result = i;
        }
    } else {
        for (; i < end; i++, p++) {
            if (p->active >= 0) {
                unsigned int other;
                Info *info;
                if (special && !(p->id & 0x1000000)) continue;
                if (!special && (p->id & 0x1000000)) continue;
                other = p->id;
                info = &(*(Info **)(data_0219b2e0 + 0x34))[(unsigned short)other];
                if (kind) same = kind == (info->kind & 31);
                if (p->slot != slot) continue;
                if (!same && other != id && p->arg != arg) continue;
                if (p->flags & 0x3003) continue;
                count++;
                if (!best || p->priority < best->priority) best = p;
            } else result = i;
        }
    }
    if (count >= limit || (result < 0 && best)) result = best->active;
    if (result >= 0) return result;
    p = &data_0219b760[start];
    {
        int age = 255;
        if (start < end) {
            for (; start < end; start++, p++) {
                if (p->active < 0) continue;
                if (p->age < age && (p->id & 0x1000000)) {
                    age = p->age;
                    result = start;
                }
            }
        }
    }
    return result;
}
