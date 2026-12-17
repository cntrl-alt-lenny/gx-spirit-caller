extern int func_ov006_021b6ad8(char *base, int sel, int n, int flag);
extern char *func_ov006_021b6be0(char *base, int sel, int idx);
extern int func_02037208(int a0, int a1, int a2, int a3);
extern char data_ov006_0224f448[];

typedef struct {
    int first, offset;
    char pad08[8];
} List;

typedef struct {
    char pad00[0x50];
    int action, param, mode;
    char pad5c[8];
    int side;
    char pad68[0xc];
    int pending, f78, state, message;
    char *entry;
    char pad88[0x14];
    List lists[2];
} State;

typedef enum { FIRST, SECOND } Selection;

int func_ov006_021c2f34(State *self) {
    char *base;
    int n;
    int changed;
    int result;
    Selection sel;

    base = data_ov006_0224f448;
    sel = !self->side ? FIRST : SECOND;
    changed = 0;
    result = 0;
    n = self->lists[self->side].offset + self->lists[self->side].first;
    switch (self->mode) {
    case 0:
    case 6:
        self->state = 7;
        if (self->side == 0) {
            if (func_ov006_021b6ad8(base, changed, n, changed)) self->message = 6;
            else self->message = 7;
            changed = 1;
        } else self->message = 8;
        self->entry = 0;
        break;
    case 1:
        if (self->side == 0) {
            if (func_ov006_021b6ad8(base, changed, n, changed)) {
                self->state = 7;
                self->message = 9;
                self->entry = 0;
                changed = 1;
            }
        } else {
            if (func_ov006_021b6ad8(base, 1, n, changed)) {
                self->state = 7;
                self->message = 9;
                self->entry = 0;
                changed = 1;
            }
        }
        break;
    case 3:
        if (self->side == 0 && func_ov006_021b6ad8(base, changed, n, changed)) {
            self->action = 2;
            self->param = n;
            self->pending = 1;
            changed = 1;
            result = 1;
        }
        break;
    case 2:
        if (self->side == 0 && func_ov006_021b6ad8(base, changed, n, changed)) {
            self->state = 7;
            self->message = 10;
            self->entry = 0;
            changed = 1;
        }
        break;
    case 4:
        if (func_ov006_021b6ad8(base, sel, n, changed)) {
            self->action = 3;
            self->param = (unsigned short)n | ((unsigned short)sel << 16);
            self->pending = 1;
            changed = 1;
            result = 1;
        }
        break;
    case 5:
        if (self->side == 0 && func_ov006_021b6ad8(base, changed, n, changed)) {
            self->state = 7;
            self->message = 11;
            self->entry = func_ov006_021b6be0(base, changed, n);
            changed = 1;
        }
        break;
    }
    if (result) func_02037208(58, -1, 0, 1);
    else if (changed) func_02037208(70, -1, 0, 1);
    else func_02037208(67, -1, 0, 1);
    return result;
}
