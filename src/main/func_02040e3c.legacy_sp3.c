extern char data_020fe7f0[], data_020fe7f8[], data_020fe7fc[], data_020fe808[], data_020fe80c[], data_020fe810[], data_020fe814[], data_020fe818[];
typedef struct { char *first; char *second; } Entry;
typedef struct { Entry *entries; int capacity; int count; } Table;
extern int func_020410ec(char *self, Table *table, const char *first, const char *second);
extern void func_020945f4(void *, int, unsigned);
extern int func_020aaddc(const char *s);
extern int func_020ab054(unsigned char *s1, unsigned char *s2, int n);
extern unsigned char *func_020ab0c4(unsigned char *haystack, const unsigned char *needle);
#define FIND(s,n) ((char *)func_020ab0c4((unsigned char *)(s), (const unsigned char *)(n)))
int func_02040e3c(char *self, int flag) {
    Table table;
    int c;
    char *sep;
    char *start, *end, *p, *q, *a, *b, *text, *header;
    int saved0, d;
    table.entries = (Entry *)(self + 0x1a34);
    table.capacity = 0x20;
    table.count = 0;
    func_020945f4(table.entries, 0, 0x100);
    text = *(char **)(self + 0x1a04);
    start = FIND(text, data_020fe7f0);
    if (start == 0) return 0;
    end = start + 4 + func_020aaddc(start + 4);
    q = FIND(text, data_020fe7f8);
    if (q == 0) return 0;
    header = q + 1;
    saved0 = header[3];
    header[3] = 0;
    if (func_020410ec(self, &table, data_020fe7fc, header) != 1) {
        header[3] = saved0;
        return 0;
    }
    header[3] = saved0;
    if (flag == 1 || func_020ab054((unsigned char *)header, (unsigned char *)data_020fe808, 3) != 0) return 1;
    p = FIND(header + 4, data_020fe80c);
    if (p == 0) return 0;
    p += 2;
    while (p[0] != 13 && p[1] != 10) {
        a = FIND(p, data_020fe810);
        if (a == 0) break;
        c = *a;
        q = a + 2;
        *a = 0;
        b = FIND(q, data_020fe80c);
        if (b == 0) { *a = c; break; }
        d = *b;
        *b = 0;
        if (func_020410ec(self, &table, p, q) != 1) {
            *a = c; *b = d; return 0;
        }
        p = q + func_020aaddc(q) + 2;
        *a = c; *b = d;
    }
    p = start + 4;
    while (p < end) {
        sep = FIND(p, data_020fe814);
        if (sep == 0) break;
        c = *sep;
        q = sep + 1;
        *sep = 0;
        b = FIND(q, data_020fe818);
        if (b == 0) b = FIND(q, data_020fe80c);
        if (b != 0) { d = *b; *b = 0; }
        if (func_020410ec(self, &table, p, q) != 1) {
            *sep = c;
            if (b != 0) *b = d;
            return 0;
        }
        p = q + func_020aaddc(q) + 1;
        *sep = c;
        if (b != 0) *b = d;
    }
    return 1;
}
