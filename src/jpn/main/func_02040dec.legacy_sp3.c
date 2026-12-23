extern char data_020fe710[], data_020fe718[], data_020fe71c[], data_020fe728[], data_020fe72c[], data_020fe730[], data_020fe734[], data_020fe738[];
typedef struct { char *first; char *second; } Entry;
typedef struct { Entry *entries; int capacity; int count; } Table;
extern int func_0204109c(char *self, Table *table, const char *first, const char *second);
extern void func_02094500(void *, int, unsigned);
extern int func_020aace8(const char *s);
extern int func_020aaf60(unsigned char *s1, unsigned char *s2, int n);
extern unsigned char *func_020aafd0(unsigned char *haystack, const unsigned char *needle);
#define FIND(s,n) ((char *)func_020aafd0((unsigned char *)(s), (const unsigned char *)(n)))
int func_02040dec(char *self, int flag) {
    Table table;
    int c;
    char *sep;
    char *start, *end, *p, *q, *a, *b, *text, *header;
    int saved0, d;
    table.entries = (Entry *)(self + 0x1a34);
    table.capacity = 0x20;
    table.count = 0;
    func_02094500(table.entries, 0, 0x100);
    text = *(char **)(self + 0x1a04);
    start = FIND(text, data_020fe710);
    if (start == 0) return 0;
    end = start + 4 + func_020aace8(start + 4);
    q = FIND(text, data_020fe718);
    if (q == 0) return 0;
    header = q + 1;
    saved0 = header[3];
    header[3] = 0;
    if (func_0204109c(self, &table, data_020fe71c, header) != 1) {
        header[3] = saved0;
        return 0;
    }
    header[3] = saved0;
    if (flag == 1 || func_020aaf60((unsigned char *)header, (unsigned char *)data_020fe728, 3) != 0) return 1;
    p = FIND(header + 4, data_020fe72c);
    if (p == 0) return 0;
    p += 2;
    while (p[0] != 13 && p[1] != 10) {
        a = FIND(p, data_020fe730);
        if (a == 0) break;
        c = *a;
        q = a + 2;
        *a = 0;
        b = FIND(q, data_020fe72c);
        if (b == 0) { *a = c; break; }
        d = *b;
        *b = 0;
        if (func_0204109c(self, &table, p, q) != 1) {
            *a = c; *b = d; return 0;
        }
        p = q + func_020aace8(q) + 2;
        *a = c; *b = d;
    }
    p = start + 4;
    while (p < end) {
        sep = FIND(p, data_020fe734);
        if (sep == 0) break;
        c = *sep;
        q = sep + 1;
        *sep = 0;
        b = FIND(q, data_020fe738);
        if (b == 0) b = FIND(q, data_020fe72c);
        if (b != 0) { d = *b; *b = 0; }
        if (func_0204109c(self, &table, p, q) != 1) {
            *sep = c;
            if (b != 0) *b = d;
            return 0;
        }
        p = q + func_020aace8(q) + 1;
        *sep = c;
        if (b != 0) *b = d;
    }
    return 1;
}
