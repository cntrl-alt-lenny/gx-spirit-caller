typedef struct {
    int col, row;
    int pad8[6];
    unsigned flag : 1;
    unsigned : 31;
} Slot;
typedef struct {
    short x, y;
    int id, key;
} Entry;
typedef struct {
    char pad[0x40];
    int mode, field44, page, selection, sel;
    char pad54[0x4c];
    Slot slots[5];
} Ov006State;

extern Entry data_ov006_021cc588[], data_ov006_021cc3a0[], data_ov006_021cc478[];
extern Entry data_ov006_021cc40c[], data_ov006_021cc0f4[], data_ov006_021cc0dc[];
extern char data_ov006_0224f448[], data_ov006_0225df3c[];
extern int func_0202bbdc(int);
extern int func_0202de9c(int);
extern int func_ov006_021bd6bc(char *obj, int sel);
extern unsigned short func_ov006_021b6d1c(char *p, int sel, int idx, int flag);
extern int func_ov006_021b6f50(char *base, int kind, unsigned short val);
extern int func_ov006_021b7cac(int unused, int idx);
extern int func_ov006_021b8e4c(char *self, int arg, int test, int update);
extern int func_ov006_021b8f7c(void *p);
extern int func_ov006_021c8174(void *obj, int a, int b);
extern int func_ov006_021c8184(void *obj, int a, int b);
extern int func_ov006_021c8194(void *obj, int a, int b);
extern int func_ov006_021c81a4(void *obj, int a, int b, int c, int d);
extern int func_ov006_021c7964(int *obj, int index, int target, int x, int y);
extern int func_ov006_021c7f5c(int unused, int sel, int key);
extern int func_ov006_021c7edc(void *self, int target);

int func_ov006_021bd8ac(Ov006State *self) {
    Slot *slot = &self->slots[self->sel];
    Entry *chosen, *table, *entry;
    int count, i, x, y, id, amount, kind;
    unsigned short target;
    unsigned char active;
    int limit;
    unsigned char isMain, marked;
    char *menu = data_ov006_0225df3c;
    char *deck = data_ov006_0224f448;

    switch (self->mode) {
    case 0:
    case 3:
        chosen = &data_ov006_021cc588[self->selection];
        table = data_ov006_021cc3a0;
        count = 9;
        break;
    case 2:
        chosen = &data_ov006_021cc478[self->selection];
        table = data_ov006_021cc40c;
        count = 9;
        break;
    default:
        chosen = &data_ov006_021cc0f4[self->selection];
        table = data_ov006_021cc0dc;
        count = 2;
        break;
    }
    if (self->page == 0) {
        int j;
        int found;
        found = 0;
        for (j = 0; j < count; j++) {
            entry = &table[j];
            if (entry->key == chosen->key) {
                found = 1;
                break;
            }
        }
        if (chosen->key == 4) {
            switch (func_ov006_021b7cac((int)deck, self->sel)) {
            case 0: id = 21; break;
            case 1: id = 22; break;
            case 2:
            case 3: id = 23; break;
            case 6: id = 24; break;
            case 4: id = 25; break;
            case 5: id = 26; break;
            case 7: id = 27; break;
            case 8: id = 28; break;
            case 9: id = 29; break;
            default: id = -1; found = 0; break;
            }
        } else {
            id = entry->id;
        }
        x = entry->x;
        y = entry->y;
        active = 0;
        if (!found) return 0;
    } else {
        i = func_ov006_021bd6bc((char *)self, self->sel);
        if (i < 0) return 0;
        target = func_ov006_021b6d1c(deck, self->sel, i, slot->flag);
        amount = func_ov006_021b6f50(deck, self->sel, target);
        if (!(self->mode == 0 && self->sel == 0)) {
            if (amount == 0) return 0;
        }
        kind = func_0202de9c(target);
        switch (self->sel) {
        case 0:
            if (self->mode == 2) id = 11;
            else if (kind == 3) id = 2;
            else id = 1;
            if (amount == 0) id = 3;
            break;
        case 1:
            if (self->mode == 1) id = 9;
            else if (self->mode == 2) id = 12;
            else id = 4;
            break;
        case 2:
            if (self->mode == 1) id = 10;
            else id = 5;
            break;
        case 3: id = 6; break;
        case 4:
            if (kind == 3) id = 8;
            else id = 7;
            break;
        }
        if (self->sel == 4) {
            x = slot->col * 23 + 4;
            y = slot->row * 32 + 52;
            active = 1;
        } else {
            x = slot->col * 23 + 4;
            y = slot->row * 32 + 20;
            active = 1;
        }
        if (self->mode == 0) {
            func_ov006_021b8e4c(deck, target, 1, 0);
            if (self->mode == 0) isMain = 1;
            else isMain = 0;
            if (func_ov006_021b8f7c(deck) != 0) marked = 1;
            else marked = 0;
            limit = func_0202bbdc(target);
        } else {
            isMain = 0;
            marked = 0;
            limit = func_0202bbdc(target);
        }
    }
    func_ov006_021c8174(menu, 0x322, 13);
    func_ov006_021c8184(menu, 2, 14);
    func_ov006_021c8194(menu, self->sel, slot->flag);
    if (active) func_ov006_021c81a4(menu, target, isMain, marked, limit);
    func_ov006_021c7964((int *)menu, id, -1, x, y);
    if (self->page == 0 && chosen->key == 3) {
        func_ov006_021c7edc(menu,
            func_ov006_021c7f5c((int)menu, 1,
                func_ov006_021b7cac((int)deck, self->sel)));
    }
    return 1;
}
