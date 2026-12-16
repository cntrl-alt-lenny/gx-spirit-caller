typedef struct { short x, y, w, h; } Entry;
typedef struct { Entry header; Entry entries[4]; } Table;
typedef struct { signed type:8; signed first:8; signed second:8; signed :8; } Message;
typedef struct { unsigned char x, y; } Pair;
typedef struct { unsigned char pad[0x174]; Pair coords[4]; } Positions;
extern const Table data_ov000_021b56b4[];
extern const Message data_ov012_021cc120[];
extern Positions data_ov012_021cc6dc;
extern char *func_0202c0c0(int id);
extern char *func_ov000_021adf18(char *str, int n, char *out);
extern int func_ov000_021add24(char *str, int a1, int a2);
void func_ov012_021cb400(int type, int index) {
    char text[0x40];
    Positions *p;
    const Table *table;
    int i;

    table = &data_ov000_021b56b4[type];
    p = &data_ov012_021cc6dc;
    for (i = 0; i < 4; i++) {
        func_ov000_021adf18(func_0202c0c0(data_ov012_021cc120[index].first + 0x521), i, text);
        p->coords[i].x = func_ov000_021add24(text, 12, 256) - 10;
        p->coords[i].y = table->entries[i].y + 6;
    }
}
