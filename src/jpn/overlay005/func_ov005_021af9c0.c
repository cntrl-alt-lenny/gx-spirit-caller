typedef struct { short a, b, c, d; } Entry;
typedef struct { Entry entries[5]; } Table;
typedef struct { int flag, value, count, mode, state; char pad[0x20]; Entry entries[5]; } State;
extern Table data_ov005_021b1484;
extern State gOv005_ScrollBar;
extern int Ov005_ClearScrollBar(void *o);
extern int Ov005_GetScrollThumbPosition(void *o);
int func_ov005_021af9c0(int *p)
{
    State *s = &gOv005_ScrollBar;
    Table table = data_ov005_021b1484;
    int i;
    if (p[8] > 6) {
        Ov005_ClearScrollBar(s);
        s->flag = 0;
        for (i = 0; i < 5; i++) {
            s->entries[i].a = table.entries[i].a;
            s->entries[i].b = table.entries[i].b;
            s->entries[i].c = table.entries[i].c;
            s->entries[i].d = table.entries[i].d;
        }
        s->value = p[9];
        s->count = p[8] - 6;
        s->mode = 6;
        s->state = 0;
        p[11] = Ov005_GetScrollThumbPosition(s);
    }
    return 1;
}

