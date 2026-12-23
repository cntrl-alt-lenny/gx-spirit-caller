typedef struct { int pos, scroll, count; unsigned flag:1; unsigned rest:31; } Row;
typedef struct { int id, a, b, c; } Item;
typedef struct { int kind; union { long long value; struct { int id, extra; } parts; } key; } Hit;
typedef struct { char pad[0x44]; int action, selected, index, active, f54; Hit start; int oldsum, hover; Row rows[1]; Item items[27]; int limit; } Self;
typedef struct { char pad[0x54]; unsigned short pressed, held; } Keys;
typedef struct { int a, scroll, max, d, pos, e, busy; } Global;
extern Keys data_02104acc;
extern Global gOv005_ScrollBar;
extern int data_ov006_0225dd94[];
extern void func_020060f4(int *, int *);
extern unsigned int func_02006148(void);
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern int func_020371b8(int, int, int, int);
extern int Ov005_UpdateScrollBar(Global *);
extern int func_ov006_021c5950(char *);
extern int func_ov006_021c5ce4(void *);
extern int func_ov006_021c5e38(Self *);
extern int func_ov006_021c5ff8(char *);
extern int func_ov006_021c62c0(char *);
extern int func_ov006_021c6424(char *, int, int, char *);
extern int func_ov006_021c6734(char *);
extern int func_ov006_021c6d34(int *, int, int);
extern int func_ov006_021c6e34(int *);
extern int func_ov006_021c6e70(void *, int);
extern int func_ov006_021c6e7c(void *, int);
extern int func_ov006_021c6e88(void *, int);

static inline int scrollRow(Row *row, Global *g, int *changed) {
    int old = row->scroll;
    Ov005_UpdateScrollBar(g);
    row->scroll = g->scroll;
    row->pos = g->pos;
    if (row->scroll != old) *changed = 1;
    return g->busy;
}

int func_ov006_021c52b0(Self *obj) {
    int pressed = data_02104acc.pressed, held = data_02104acc.held;
    int x, y, same;
    Hit hit;
    Global *g = &gOv005_ScrollBar;
    int changed = 0;
    Row *row;
    Row previous;
    obj->hover = -1;
    if (obj->active) {
        if (func_02006178() || func_02006160()) {
            func_020060f4(&x, &y);
            row = &obj->rows[obj->index];
            if (!row->flag || !scrollRow(row, g, &changed)) {
                func_ov006_021c6424((char *)obj, x, y, (char *)&hit);
                if (func_02006148()) {
                    obj->start.kind = hit.kind;
                    {
                        long long value = hit.key.value;
                        obj->start.key.parts.id = (int)value;
                        obj->start.key.parts.extra = (int)(value >> 32);
                    }
                    obj->oldsum = obj->rows[obj->index].scroll + obj->rows[obj->index].pos;
                } else if (func_02006160()) {
                    same = 0;
                    if (hit.kind == obj->start.kind && hit.key.value == obj->start.key.value) same = 1;
                    if (same) {
                        if (hit.kind == 1) {
                            switch (hit.key.parts.id) {
                            case 0:
                                func_020371b8(0x42, -1, 0, 1);
                                obj->action = 0;
                                return 1;
                            case 1:
                                if (obj->rows[obj->index].scroll + obj->rows[obj->index].pos < obj->limit) {
                                    func_020371b8(0x3a, -1, 0, 1);
                                    obj->action = 1;
                                    obj->selected = obj->items[obj->rows[obj->index].scroll + obj->rows[obj->index].pos].id;
                                    return 1;
                                }
                                func_020371b8(0x43, -1, 0, 1);
                                break;
                            case 2:
                                func_020371b8(0x35, -1, 0, 1);
                                func_ov006_021c6e34(data_ov006_0225dd94);
                                break;
                            }
                        } else if (hit.kind == 2 && obj->oldsum == obj->rows[obj->index].scroll + obj->rows[obj->index].pos && func_ov006_021c5950((char *)obj)) return 1;
                    }
                }
                switch (hit.kind) {
                case 1:
                    obj->hover = hit.key.parts.id;
                    break;
                case 2:
                    {
                        if (hit.key.parts.id != row->pos) func_020371b8(0x38, -1, 0, 1);
                        row->pos = hit.key.parts.id;
                        break;
                    }
                }
            }
        } else if (pressed&2) {
            func_020371b8(0x42, -1, changed, 1);
            obj->action = changed;
            return 1;
        } else if (pressed&0x401) {
            if (obj->rows[obj->index].scroll + obj->rows[obj->index].pos < obj->limit) {
                func_020371b8(0x3a, -1, changed, 1);
                obj->action = 1;
                obj->selected = obj->items[obj->rows[obj->index].scroll + obj->rows[obj->index].pos].id;
                return 1;
            }
            func_020371b8(0x43, -1, changed, 1);
        } else if (held&0xf0) {
            row = &obj->rows[obj->index];
            previous = *row;
            changed = func_ov006_021c62c0((char *)obj);
            if (held&0x40) {
                if (row->flag) {
                    if (row->scroll != 0 || row->pos != 0 || (pressed&0x40)) {
                        if (--row->pos < 0) {
                            if (row->scroll == 0) {
                                row->scroll = row->count - 6;
                                row->pos = 5;
                            } else {
                                row->scroll--;
                                row->pos++;
                            }
                            changed = 1;
                        }
                    }
                } else if (--row->pos < 0) row->pos = row->count == 0?0:row->count-1;
            } else if (held&0x80) {
                if (row->flag) {
                    if (row->scroll < row->count - 6 || row->pos != 5 || (pressed&0x80)) {
                        if (++row->pos >= 6) {
                            if (row->scroll >= row->count - 6) {
                                row->scroll = 0;
                                row->pos = 0;
                            } else {
                                row->scroll++;
                                row->pos--;
                            }
                            changed = 1;
                        }
                    }
                } else {
                    row->pos++;
                    if (row->pos >= row->count) row->pos = 0;
                }
            } else if (held&0x20) {
                if (!row->flag) row->pos = 0;
                else if (row->scroll == 0) row->pos = 0;
                else {
                    row->scroll -= 6;
                    if (row->scroll < 0) row->scroll = 0;
                    changed = 1;
                }
            } else if (held&0x10) {
                if (!row->flag) row->pos = row->count == 0?0:row->count-1;
                else if (row->scroll >= row->count - 6) row->pos = 5;
                else {
                    row->scroll += 6;
                    changed = 1;
                    if (row->scroll >= row->count - 6) row->scroll = row->count - 6;
                }
            }
            if (row->pos != previous.pos || row->scroll != previous.scroll) func_020371b8(0x38, -1, 0, 1);
        }
    }
    {
        int sum = obj->rows[obj->index].scroll + obj->rows[obj->index].pos;
        Item *items = obj->items;
        Item *item = &items[sum];
        Row *cur = &obj->rows[obj->index];
        func_ov006_021c6e70(data_ov006_0225dd94, item->a);
        func_ov006_021c6e7c(data_ov006_0225dd94, item->b);
        func_ov006_021c6e88(data_ov006_0225dd94, *(int *)((char *)items + (sum << 4)) == 0);
        func_ov006_021c6d34(data_ov006_0225dd94, item->id, 0);
        if (cur->flag) {
            g->scroll = cur->scroll;
            g->max = cur->count - 6;
            g->pos = cur->pos;
        }
    }
    func_ov006_021c5ce4(obj);
    func_ov006_021c5e38(obj);
    func_ov006_021c5ff8((char *)obj);
    if (changed) func_ov006_021c6734((char *)obj);
    return 0;
}
